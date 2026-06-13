#include "driver/gpio.h"
#include "onewire_bus.h"
#include "onewire_device.h"
#include "ds18b20.h"



void DS18B20_Init();
void readTemp(void *param);
float getTemp();
void setTemp(float temp);