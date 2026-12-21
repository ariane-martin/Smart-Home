
    #include <stdio.h>
    #include <string.h>

    #include "freertos/FreeRTOS.h"
    #include "freertos/task.h"

    #include "esp_log.h"
    #include "esp_err.h"

    #include "driver/gpio.h"
    #include "driver/i2c_master.h"

    #include "dht.h"
    #include "AppDriver.hpp"
    #include "AppMultisensor.hpp"

    // ================= PIN CONFIGURATION =================

    #define DHT_PIN       GPIO_NUM_4
    #define LDR_PIN       GPIO_NUM_27
    #define LED_PIN       GPIO_NUM_18

    #define OLED_SDA      GPIO_NUM_21
    #define OLED_SCL      GPIO_NUM_22
    #define OLED_ADDRESS  0x3C

    #define OLED_WIDTH    128
    #define OLED_HEIGHT   64

    static const char *TAG = "MULTISENSOR";

    // ================= RAINMAKER APPLICATION =================

    static app::AppDriver app_driver;
    static app::AppMultisensor app_multisensor;

    // ================= OLED VARIABLES =================

    static i2c_master_bus_handle_t i2c_bus;
    static i2c_master_dev_handle_t oled_device;

    static uint8_t framebuffer[OLED_WIDTH * OLED_HEIGHT / 8];

    // ================= FREERTOS SHARED DATA =================

    struct SensorData
    {
        float temperature;
        float humidity;
        bool dht_valid;
        bool is_dark;
    };

    static QueueHandle_t sensor_queue;

    // ================= OLED I2C =================

    static esp_err_t oled_command(uint8_t command)
    {
        uint8_t data[] = {0x00, command};

        return i2c_master_transmit(
            oled_device, data, sizeof(data), 1000
        );
    }

    static esp_err_t oled_init()
    {
        // Configure I2C master bus
        i2c_master_bus_config_t bus_config = {};

        bus_config.i2c_port = I2C_NUM_0;
        bus_config.sda_io_num = OLED_SDA;
        bus_config.scl_io_num = OLED_SCL;
        bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
        bus_config.glitch_ignore_cnt = 7;
        bus_config.flags.enable_internal_pullup = true;

        ESP_ERROR_CHECK(
            i2c_new_master_bus(&bus_config, &i2c_bus)
        );

        // Register OLED as an I2C device
        i2c_device_config_t device_config = {};

        device_config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        device_config.device_address = OLED_ADDRESS;
        device_config.scl_speed_hz = 100000;

        ESP_ERROR_CHECK(
            i2c_master_bus_add_device(
                i2c_bus,
                &device_config,
                &oled_device
            )
        );

        // SSD1306 initialization sequence
        const uint8_t commands[] = {
            0x00,
            0xAE,
            0xD5, 0x80,
            0xA8, 0x3F,
            0xD3, 0x00,
            0x40,
            0x8D, 0x14,
            0x20, 0x00,
            0xA1,
            0xC8,
            0xDA, 0x12,
            0x81, 0xCF,
            0xD9, 0xF1,
            0xDB, 0x40,
            0xA4,
            0xA6,
            0xAF
        };

        ESP_ERROR_CHECK(
            i2c_master_transmit(
                oled_device,
                commands,
                sizeof(commands),
                1000
            )
        );

        ESP_LOGI(TAG, "OLED initialized at address 0x3C");

        return ESP_OK;
    }

    // ================= FONT (3x5) =================

    static const uint8_t *get_glyph(char c)
    {
        static const uint8_t blank[5] = {0, 0, 0, 0, 0};

        static const uint8_t font[36][5] = {
            {7,5,5,5,5}, // A
            {6,5,6,5,6}, // B
            {7,4,4,4,7}, // C
            {6,5,5,5,6}, // D
            {7,4,6,4,7}, // E
            {7,4,6,4,4}, // F
            {7,4,5,5,7}, // G
            {5,5,7,5,5}, // H
            {7,2,2,2,7}, // I
            {1,1,1,5,7}, // J
            {5,5,6,5,5}, // K
            {4,4,4,4,7}, // L
            {5,7,7,5,5}, // M
            {5,7,7,7,5}, // N
            {7,5,5,5,7}, // O
            {6,5,6,4,4}, // P
            {7,5,5,7,1}, // Q
            {6,5,6,5,5}, // R
            {7,4,7,1,7}, // S
            {7,2,2,2,2}, // T
            {5,5,5,5,7}, // U
            {5,5,5,5,2}, // V
            {5,5,7,7,5}, // W
            {5,5,2,5,5}, // X
            {5,5,2,2,2}, // Y
            {7,1,2,4,7}, // Z

            {7,5,5,5,7}, // 0
            {2,6,2,2,7}, // 1
            {7,1,7,4,7}, // 2
            {7,1,7,1,7}, // 3
            {5,5,7,1,1}, // 4
            {7,4,7,1,7}, // 5
            {7,4,7,5,7}, // 6
            {7,1,1,1,1}, // 7
            {7,5,7,5,7}, // 8
            {7,5,7,1,7}  // 9
        };

        if (c >= 'a' && c <= 'z')
            c -= 32;

        if (c >= 'A' && c <= 'Z')
            return font[c - 'A'];

        if (c >= '0' && c <= '9')
            return font[26 + c - '0'];

        return blank;
    }

    // ================= DRAWING FUNCTIONS =================

    static void draw_pixel(int x, int y)
    {
        if (x < 0 || x >= OLED_WIDTH ||
            y < 0 || y >= OLED_HEIGHT)
            return;

        int index = x + (y / 8) * OLED_WIDTH;

        framebuffer[index] |= (1 << (y % 8));
    }

    static void draw_text(int x, int y, const char *text)
    {
        while (*text)
        {
            char c = *text++;

            if (c == ':')
            {
                draw_pixel(x + 2, y + 2);
                draw_pixel(x + 2, y + 8);
            }
            else if (c == '.')
            {
                draw_pixel(x + 2, y + 8);
            }
            else if (c == '%')
            {
                draw_pixel(x, y);
                draw_pixel(x + 2, y + 2);
                draw_pixel(x + 4, y + 4);
                draw_pixel(x, y + 8);
                draw_pixel(x + 4, y);
            }
            else if (c == '-')
            {
                for (int i = 0; i < 5; i++)
                    draw_pixel(x + i, y + 5);
            }
            else if (c != ' ')
            {
                const uint8_t *glyph = get_glyph(c);

                for (int row = 0; row < 5; row++)
                {
                    for (int col = 0; col < 3; col++)
                    {
                        if (glyph[row] & (1 << (2 - col)))
                        {
                            for (int dy = 0; dy < 2; dy++)
                            {
                                for (int dx = 0; dx < 2; dx++)
                                {
                                    draw_pixel(
                                        x + col * 2 + dx,
                                        y + row * 2 + dy
                                    );
                                }
                            }
                        }
                    }
                }
            }

            x += 8;
        }
    }

    // ================= OLED DISPLAY UPDATE =================

    static void oled_update()
    {
        for (int page = 0; page < 8; page++)
        {
            ESP_ERROR_CHECK(oled_command(0xB0 + page));
            ESP_ERROR_CHECK(oled_command(0x00));
            ESP_ERROR_CHECK(oled_command(0x10));

            uint8_t data[129];

            data[0] = 0x40;

            memcpy(
                &data[1],
                &framebuffer[page * OLED_WIDTH],
                OLED_WIDTH
            );

            ESP_ERROR_CHECK(
                i2c_master_transmit(
                    oled_device,
                    data,
                    sizeof(data),
                    1000
                )
            );
        }
    }

    // ================= OLED SHOW DATA =================

    static void oled_show_data(
        float temperature,
        float humidity,
        const char *light_status
    )
    {
        memset(framebuffer, 0, sizeof(framebuffer));

        char line[32];

        draw_text(24, 2, "SMART HOME");

        snprintf(line, sizeof(line), "TEMP: %.1f C", temperature);
        draw_text(4, 18, line);

        snprintf(line, sizeof(line), "HUM: %.1f %%", humidity);
        draw_text(4, 34, line);

        snprintf(line, sizeof(line), "LIGHT: %s", light_status);
        draw_text(4, 50, line);

        oled_update();
    }

    // ================= GPIO CONFIGURATION =================

    static void configure_gpio()
    {
        gpio_config_t ldr_config = {};

        ldr_config.pin_bit_mask = (1ULL << LDR_PIN);
        ldr_config.mode = GPIO_MODE_INPUT;
        ldr_config.pull_up_en = GPIO_PULLUP_DISABLE;
        ldr_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
        ldr_config.intr_type = GPIO_INTR_DISABLE;

        ESP_ERROR_CHECK(gpio_config(&ldr_config));

        gpio_config_t led_config = {};

        led_config.pin_bit_mask = (1ULL << LED_PIN);
        led_config.mode = GPIO_MODE_OUTPUT;
        led_config.pull_up_en = GPIO_PULLUP_DISABLE;
        led_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
        led_config.intr_type = GPIO_INTR_DISABLE;

        ESP_ERROR_CHECK(gpio_config(&led_config));

        gpio_set_level(LED_PIN, 0);

        ESP_LOGI(TAG, "GPIO configuration completed");
    }


    // ================= FREERTOS TASKS =================


    // Task 1: Read sensors and control LED
    static void SensorTask(void *pvParameters)
    {
        SensorData data = {};

        TickType_t last_wake_time = xTaskGetTickCount();
        TickType_t last_report_time = xTaskGetTickCount();

        const TickType_t sensor_interval = pdMS_TO_TICKS(2000);
        const TickType_t rainmaker_interval = pdMS_TO_TICKS(5000);

        while (true)
        {
            // Read DHT11
            esp_err_t result = dht_read_float_data(
                DHT_TYPE_DHT11,
                DHT_PIN,
                &data.humidity,
                &data.temperature
            );

            if (result == ESP_OK)
            {
                data.dht_valid = true;

                ESP_LOGI(TAG, "Temperature: %.1f C", data.temperature);
                ESP_LOGI(TAG, "Humidity: %.1f %%", data.humidity);
            }
            else
            {
                data.dht_valid = false;

                ESP_LOGE(
                    TAG,
                    "DHT11 reading failed: %s",
                    esp_err_to_name(result)
                );
            }

            // Read LDR
            int light_state = gpio_get_level(LDR_PIN);

            data.is_dark = (light_state == 1);

            if (data.is_dark)
            {
                gpio_set_level(LED_PIN, 1);
                ESP_LOGI(TAG, "Light Status: DARK - LED ON");
            }
            else
            {
                gpio_set_level(LED_PIN, 0);
                ESP_LOGI(TAG, "Light Status: BRIGHT - LED OFF");
            }

            // Send latest sensor data to DisplayTask
            xQueueOverwrite(sensor_queue, &data);

            // Report sensor readings to RainMaker every 5 seconds
            TickType_t current_time = xTaskGetTickCount();

            if (data.dht_valid &&
                (current_time - last_report_time >= rainmaker_interval))
            {
                app_multisensor.updateSensorData(
                    data.temperature,
                    data.humidity,
                    data.is_dark
                );

                last_report_time = current_time;

                ESP_LOGI(
                    TAG,
                    "RainMaker update submitted (5-second interval)"
                );
            }

            // Check remaining SensorTask stack
            ESP_LOGI(
                TAG,
                "SensorTask stack remaining: %u",
                (unsigned int)uxTaskGetStackHighWaterMark(NULL)
            );

            // Maintain a 2-second sensor reading interval
            vTaskDelayUntil(
                &last_wake_time,
                sensor_interval
            );
        }
    }

    // Task 2: Update OLED display
    static void DisplayTask(void *pvParameters)
    {
        SensorData received_data;

        while (true)
        {
            // Wait for sensor data
            if (xQueueReceive(
                    sensor_queue,
                    &received_data,
                    portMAX_DELAY
                ) == pdTRUE)
            {
                if (received_data.dht_valid)
                {
                    const char *light_status =
                        received_data.is_dark ? "DARK" : "BRIGHT";

                    ESP_LOGI(TAG, "DisplayTask: Updating OLED");

                    oled_show_data(
                        received_data.temperature,
                        received_data.humidity,
                        light_status
                    );

                    // Check remaining DisplayTask stack
                    ESP_LOGI(
                        TAG,
                        "DisplayTask stack remaining: %u",
                        (unsigned int)uxTaskGetStackHighWaterMark(NULL)
                    );
                }
            }
        }
    }

    // ================= MAIN APPLICATION =================

    extern "C" void app_main(void)
    {
        ESP_LOGI(TAG, "SMART HOME MULTISENSOR STARTING");

        // Initialize Wi-Fi and NVS
        app_driver.init();

        // Initialize the RainMaker Multisensor device
        app_multisensor.init();

        // Start ESP RainMaker
        app_multisensor.start();

        // Start Wi-Fi provisioning
        app_driver.start();

        // Configure GPIO pins
        configure_gpio();

        // Initialize OLED
        ESP_ERROR_CHECK(oled_init());

        // Create queue with one sensor data slot
        sensor_queue = xQueueCreate(1, sizeof(SensorData));

        if (sensor_queue == NULL)
        {
            ESP_LOGE(TAG, "Failed to create sensor queue");
            return;
        }

        // Create SensorTask
        BaseType_t sensor_result = xTaskCreate(
            SensorTask,
            "SensorTask",
            4096,
            NULL,
            5,
            NULL
        );

        // Create DisplayTask
        BaseType_t display_result = xTaskCreate(
            DisplayTask,
            "DisplayTask",
            4096,
            NULL,
            4,
            NULL
        );

        if (sensor_result != pdPASS || display_result != pdPASS)
        {
            ESP_LOGE(TAG, "Failed to create FreeRTOS tasks");
            return;
        }

        ESP_LOGI(TAG, "SensorTask started");
        ESP_LOGI(TAG, "DisplayTask started");
        ESP_LOGI(TAG, "Multisensor system running");
    }
