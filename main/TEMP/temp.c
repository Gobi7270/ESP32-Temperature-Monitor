#include "temp.h"
#include "uart_app.h"


// Create the 1-Wire bus handle
onewire_bus_handle_t bus = NULL;

static ds18b20_device_handle_t ds18b20 = NULL;

onewire_device_t next_onewire_device;
esp_err_t search_result = ESP_OK;

// 1-Wire bus configuration
onewire_bus_config_t bus_config = {
    .bus_gpio_num = 25, // GPIO pin connected to the 1-Wire bus data line
    .flags = {
        .en_pull_up = false, // Set true to enable internal pull-up (external pull-up recommended)
    }};

onewire_bus_rmt_config_t rmt_config = {
    .max_rx_bytes = 10, // 1byte ROM command + 8byte ROM number + 1byte device command
};

// Send Temp data to Display
static float globTemperature;

// DS18B20 Initialization
void DS18B20_Init()
{
    ESP_ERROR_CHECK(onewire_new_bus_rmt(&bus_config, &rmt_config, &bus));
    onewire_device_iter_handle_t iter = NULL;
    ESP_ERROR_CHECK(onewire_new_device_iter(bus, &iter));
    search_result = onewire_device_iter_get_next(iter, &next_onewire_device);

    if (search_result != ESP_OK)
    {
        printf("DS18B20 Not Found\n");
    }
    else
    {
        printf("DS18B20 Device Found\n");
        ds18b20_config_t ds_cfg = {};

        ESP_ERROR_CHECK(
            ds18b20_new_device_from_enumeration(
                &next_onewire_device,
                &ds_cfg,
                &ds18b20));
    }
    onewire_del_device_iter(iter);
}

void readTemp(void *param)
{
    float temperature;
    while (1)
    {
        ESP_ERROR_CHECK(
            ds18b20_trigger_temperature_conversion_for_all(bus));

        vTaskDelay(1000 / portTICK_PERIOD_MS);

        ESP_ERROR_CHECK(ds18b20_get_temperature(ds18b20, &temperature));
        
        setTemp(temperature);
        printf("Temperature: %.2f C\n", temperature);
        printf("readTemp: %d\n",uxTaskGetStackHighWaterMark(NULL));

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

float getTemp()
{
    return globTemperature;
}

void setTemp(float temp)
{
    globTemperature = temp;
}