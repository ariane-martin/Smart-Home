
#pragma once

#include "AppNode.hpp"
#include "driver/gpio.h"

namespace app
{
    class AppPlug : public AppNode
    {
    private:
        static constexpr gpio_num_t RELAY_PIN = GPIO_NUM_19;
        static constexpr gpio_num_t LED_PIN = GPIO_NUM_2;
        static constexpr gpio_num_t BUTTON_PIN = GPIO_NUM_23;

        // Temporary assumption: relay activates with HIGH.
        // We will verify the HW-482 trigger polarity during testing.
        static constexpr uint32_t RELAY_ON_LEVEL = 1;

        esp_rmaker_param_t *m_power_param = nullptr;
        bool m_state = false;

        void update(bool val);

        static void buttonTask(void *arg);
        static void definePlug(esp_rmaker_device_t *device, void *arg);

        static esp_err_t requestHandler(
            const esp_rmaker_device_t *device,
            const esp_rmaker_param_t *param,
            const esp_rmaker_param_val_t val,
            void *priv_data,
            esp_rmaker_write_ctx_t *ctx);

    public:
        AppPlug()
            : AppNode({"Plug Node", "esp.node.plug", "Plug",
                       "esp.device.plug", definePlug, this})
        {
        }

        void init() override
        {
            // Configure relay and LED as outputs.
            gpio_config_t output_config = {};
            output_config.pin_bit_mask =
                (1ULL << RELAY_PIN) | (1ULL << LED_PIN);
            output_config.mode = GPIO_MODE_OUTPUT;
            output_config.pull_up_en = GPIO_PULLUP_DISABLE;
            output_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
            output_config.intr_type = GPIO_INTR_DISABLE;
            gpio_config(&output_config);

            // Configure pushbutton as input with internal pull-up.
            gpio_config_t button_config = {};
            button_config.pin_bit_mask = (1ULL << BUTTON_PIN);
            button_config.mode = GPIO_MODE_INPUT;
            button_config.pull_up_en = GPIO_PULLUP_ENABLE;
            button_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
            button_config.intr_type = GPIO_INTR_DISABLE;
            gpio_config(&button_config);

            // Start with relay and LED OFF.
            gpio_set_level(RELAY_PIN, RELAY_ON_LEVEL == 1 ? 0 : 1);
            gpio_set_level(LED_PIN, 0);

            // Initialize the RainMaker node.
            AppNode::init();

            // Start the button monitoring task.
            xTaskCreate(
                buttonTask,
                "PlugButton",
                2048,
                this,
                5,
                nullptr);
        }
    };

    void AppPlug::update(bool val)
    {
        m_state = val;

        // Control the relay.
        gpio_set_level(
            RELAY_PIN,
            val ? RELAY_ON_LEVEL : (RELAY_ON_LEVEL == 1 ? 0 : 1));

        // Update the status LED.
        gpio_set_level(LED_PIN, val ? 1 : 0);

        // Report the new state to ESP RainMaker.
        if (m_power_param != nullptr)
        {
            esp_rmaker_param_update_and_report(
                m_power_param,
                esp_rmaker_bool(val));
        }

        ESP_LOGI("AppPlug", "Smart Plug: %s", val ? "ON" : "OFF");
    }

    void AppPlug::buttonTask(void *arg)
    {
        AppPlug *obj = static_cast<AppPlug *>(arg);

        while (true)
        {
            // Button is pressed when GPIO23 reads LOW.
            if (gpio_get_level(BUTTON_PIN) == 0)
            {
                vTaskDelay(pdMS_TO_TICKS(30)); // Debounce

                if (gpio_get_level(BUTTON_PIN) == 0)
                {
                    obj->update(!obj->m_state);

                    // Wait until the button is released.
                    while (gpio_get_level(BUTTON_PIN) == 0)
                    {
                        vTaskDelay(pdMS_TO_TICKS(20));
                    }
                }
            }

            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }

    esp_err_t AppPlug::requestHandler(
        const esp_rmaker_device_t *device,
        const esp_rmaker_param_t *param,
        const esp_rmaker_param_val_t val,
        void *priv_data,
        esp_rmaker_write_ctx_t *ctx)
    {
        AppPlug *obj = static_cast<AppPlug *>(priv_data);
        obj->update(val.val.b);
        return ESP_OK;
    }

    void AppPlug::definePlug(esp_rmaker_device_t *device, void *arg)
    {
        AppPlug *obj = static_cast<AppPlug *>(arg);

        obj->m_power_param =
            esp_rmaker_power_param_create("power", false);

        esp_rmaker_device_add_param(device, obj->m_power_param);
        esp_rmaker_device_assign_primary_param(
            device, obj->m_power_param);

        esp_rmaker_device_add_cb(device, requestHandler, nullptr);
    }
}
