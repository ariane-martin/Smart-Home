
#pragma once

#include "AppNode.hpp"

namespace app
{
    class AppMultisensor : public AppNode
    {
    private:
        esp_rmaker_param_t *m_temperature_param = nullptr;
        esp_rmaker_param_t *m_humidity_param = nullptr;
        esp_rmaker_param_t *m_light_param = nullptr;

        static void defineMultisensor(
            esp_rmaker_device_t *device,
            void *arg);

    public:
        AppMultisensor()
            : AppNode({
                  "Multisensor Node",
                  "esp.node.multisensor",
                  "Multisensor",
                  "esp.device.multisensor",
                  defineMultisensor,
                  this
              })
        {
        }

        void updateSensorData(
            float temperature,
            float humidity,
            bool is_dark)
        {
            if (m_temperature_param != nullptr)
            {
                esp_rmaker_param_update_and_report(
                    m_temperature_param,
                    esp_rmaker_float(temperature));
            }

            if (m_humidity_param != nullptr)
            {
                esp_rmaker_param_update_and_report(
                    m_humidity_param,
                    esp_rmaker_float(humidity));
            }

            if (m_light_param != nullptr)
            {
                esp_rmaker_param_update_and_report(
                    m_light_param,
                    esp_rmaker_str(is_dark ? "DARK" : "BRIGHT"));
            }
        }
    };

    void AppMultisensor::defineMultisensor(
        esp_rmaker_device_t *device,
        void *arg)
    {
        AppMultisensor *obj =
            static_cast<AppMultisensor *>(arg);

        obj->m_temperature_param =
            esp_rmaker_param_create(
                "Temperature",
                ESP_RMAKER_PARAM_TEMPERATURE,
                esp_rmaker_float(0),
                PROP_FLAG_READ);

        obj->m_humidity_param =
            esp_rmaker_param_create(
                "Humidity",
                "humidity",
                esp_rmaker_float(0),
                PROP_FLAG_READ);

        obj->m_light_param =
            esp_rmaker_param_create(
                "Light Status",
                "light_status",
                esp_rmaker_str("UNKNOWN"),
                PROP_FLAG_READ);

        esp_rmaker_device_add_param(
            device, obj->m_temperature_param);

        esp_rmaker_device_add_param(
            device, obj->m_humidity_param);

        esp_rmaker_device_add_param(
            device, obj->m_light_param);
    }
}
