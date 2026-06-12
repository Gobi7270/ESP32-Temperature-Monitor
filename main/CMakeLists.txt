idf_component_register(SRCS main.c 
                    uart_app/uart_app.c
                    LEDD/ledd.c
                    TEMP/temp.c
                    INCLUDE_DIRS "uart_app"
                    "LEDD"
                    "TEMP"
                    REQUIRES 
                    esp_driver_uart
                    esp_driver_gpio
                    esp_driver_i2c
                    )
 