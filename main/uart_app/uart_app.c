#include "uart_app.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// UART buffer size
static const int uart_buffer_size = (1024 * 2);

// UART queue handle
static QueueHandle_t uart_queue;

// UART port selection
static const uart_port_t uart_num = UART_NUM_0;


// UART configuration
static uart_config_t uart_config = {
    .baud_rate = 115200,
    .data_bits = UART_DATA_8_BITS,
    .parity = UART_PARITY_DISABLE,
    .stop_bits = UART_STOP_BITS_1,
    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
};

// Test string
static char *test_str = "This is a test string.\n";

// UART Initialization
void UART_Init(void)
{
    // Install UART driver
    ESP_ERROR_CHECK(
        uart_driver_install(
            uart_num,
            uart_buffer_size,
            uart_buffer_size,
            10,
            &uart_queue,
            0));

    // Configure UART parameters
    ESP_ERROR_CHECK(
        uart_param_config(
            uart_num,
            &uart_config));

    // Configure UART pins
    ESP_ERROR_CHECK(
        uart_set_pin(
            uart_num,
            GPIO_NUM_32,        // TX
            GPIO_NUM_33,        // RX
            UART_PIN_NO_CHANGE, // RTS
            UART_PIN_NO_CHANGE, // CTS
            UART_PIN_NO_CHANGE, // DTR
            UART_PIN_NO_CHANGE  // DSR
            ));
}

// UART Write Function
bool UART_Write(char *str)
{
    uart_write_bytes(
        uart_num,
        str,
        strlen(str));

    return true;
}

// UART TX Task
void UART_TX_Task(void *param)
{
    while (1)
    {
        //UART_Write(test_str);
        printf("UART TX Task Success\n");

        // Delay 1 second
        printf("UART_TX_Task: %d\n",uxTaskGetStackHighWaterMark(NULL));
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void UART_RX_Task(void *param)
{
    // Read data from UART.
    char data[128];
    int length = 0;

    while (1)
    {
        ESP_ERROR_CHECK(uart_get_buffered_data_len(uart_num, (size_t *)&length));
        if (length > 0)
        {
            length = uart_read_bytes(uart_num, data, length, 1000);
            data[length] = '\0';
            printf("%s\n Data Recevied: ", data);
            // UART_Write(data);
        }
        printf("UART_RX_Task: %d\n",uxTaskGetStackHighWaterMark(NULL));

        vTaskDelay(2000 / portTICK_PERIOD_MS);
    }
}