#include "uart_app.h"
#include "driver/i2c_master.h"


void SSD1306_Init(void);
void I2C_Init(void);
void I2C_Scanner(void);
void displayTemp(void *param);
void SSD1306_SendCommand(uint8_t cmd);
void SSD1306_SendData(uint8_t data);
void SSD1306_Test();
void SSD1306_ClearScreen(void);