
#include <stdio.h>
#include "uart_app.h"
#include "ledd.h"
#include "temp.h"


// Main Application
void app_main(void)
{
    // Initialize UART
    UART_Init();
    DS18B20_Init();
    I2C_Init();
    I2C_Scanner(); // Scan first to find the address
    SSD1306_Init();
    printf("Init Success");

    // Create UART task
    xTaskCreate(
        UART_TX_Task,     // Task function
        "UART_TX_TASK",   // Task name
        2048,             // Stack size
        NULL,             // Parameters
        5,                // Priority
        NULL              // Task handle
    );

    xTaskCreate(
        UART_RX_Task,     // Task function
        "UART_RX_Task",   // Task name
        2048,               // Stack size for task
        NULL,               // Parameters for task
        5,                  // Priority for task
        NULL                // Task handle
    );

    xTaskCreate(
        readTemp,
        "readTemp",
        2048,
        NULL,
        5,
        NULL
        );

    xTaskCreate(
        displayTemp,
        "displayTemp",
        2048,
        NULL,
        5,
        NULL
    );

    printf("Task Created\n");
}