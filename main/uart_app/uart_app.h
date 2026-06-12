#include "driver/uart.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "driver/gpio.h"


void UART_Init(void);
bool UART_Write(char* str);
void vTaskCode( void * param );
void UART_TX_Task(void *param);
void UART_RX_Task(void *param);


