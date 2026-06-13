#include "ledd.h"
#include "temp.h"
#include <stdio.h>

// I2C Port
static const i2c_port_num_t i2c_port = I2C_NUM_0;

// I2C Bus Handle
i2c_master_bus_handle_t cmdI2c = NULL;

// OLED Device Handle
i2c_master_dev_handle_t dev_handle;


// I2C Bus Config
i2c_master_bus_config_t i2c_config = {
    .i2c_port = i2c_port,
    .sda_io_num = GPIO_NUM_26,
    .scl_io_num = GPIO_NUM_27,
    .clk_source = I2C_CLK_SRC_DEFAULT,
    .glitch_ignore_cnt = 7,
    .flags.enable_internal_pullup = true,
};


// OLED Device Config
i2c_device_config_t dev_cfg = {
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    .device_address = 0x3C,
    .scl_speed_hz = 100000,
};


// I2C Init
void I2C_Init(void)
{
    ESP_ERROR_CHECK(
        i2c_new_master_bus(
            &i2c_config,
            &cmdI2c
        )
    );

    ESP_ERROR_CHECK(
        i2c_master_bus_add_device(
            cmdI2c,
            &dev_cfg,
            &dev_handle
        )
    );

    printf("I2C Initialized\n");
}

const uint8_t Font5x7[][5] =
{
    // 0
    {0x7E,0x81,0x81,0x81,0x7E},

    // 1
    {0x00,0x82,0xFF,0x80,0x00},

    // 2
    {0xE2,0x91,0x91,0x91,0x8E},

    // 3
    {0x42,0x81,0x89,0x89,0x76},

    // 4
    {0x1C,0x12,0x11,0xFF,0x10},

    // 5
    {0x4F,0x89,0x89,0x89,0x71},

    // 6
    {0x7E,0x89,0x89,0x89,0x72},

    // 7
    {0x01,0x01,0xF1,0x09,0x07},

    // 8
    {0x76,0x89,0x89,0x89,0x76},

    // 9
    {0x4E,0x91,0x91,0x91,0x7E},

    // .
    {0x00,0x80,0x80,0x00,0x00},

    // C
    {0x7E,0x81,0x81,0x81,0x42},

    // :
    {0x00,0x66,0x66,0x00,0x00},

    // Space
    {0x00,0x00,0x00,0x00,0x00}
};


// I2C Scanner
void I2C_Scanner(void)
{
    for (int DsipAddress = 0; DsipAddress < 127; DsipAddress++)
    {
        if (
            i2c_master_probe(
                cmdI2c,
                DsipAddress,
                1000
            ) == ESP_OK
        )
        {
            printf("\n0x%X : OLED Found", DsipAddress);
        }
    }
}



// Send Command
void SSD1306_SendCommand(uint8_t cmd)
{
    uint8_t data[2] = {0x00, cmd};

    ESP_ERROR_CHECK(
        i2c_master_transmit(
            dev_handle,
            data,
            2,
            -1
        )
    );
}



// Send Display Data
void SSD1306_SendData(uint8_t dispData)
{
    uint8_t data[2] = {0x40, dispData};

    ESP_ERROR_CHECK(
        i2c_master_transmit(
            dev_handle,
            data,
            2,
            -1
        )
    );
}



// Clear Full Display
void SSD1306_ClearScreen(void)
{
    // Full column range
    SSD1306_SendCommand(0x21);
    SSD1306_SendCommand(0x00);
    SSD1306_SendCommand(0x7F);

    // Full page range
    SSD1306_SendCommand(0x22);
    SSD1306_SendCommand(0x00);
    SSD1306_SendCommand(0x07);

    // Optimized Clear: Send 128 bytes of 0x00 per page (8 pages total)
    uint8_t clear_data[129]; 
    clear_data[0] = 0x40; // Control byte for data stream
    memset(&clear_data[1], 0, 128); // Fill buffer with black pixels (0x00)

    for (int i = 0; i < 8; i++) {
        ESP_ERROR_CHECK(i2c_master_transmit(dev_handle, clear_data, 129, -1));
    }
}

// OLED Hardware Initialization
void SSD1306_Init(void)
{
    // Display OFF
    SSD1306_SendCommand(0xAE);

    // Set Memory Addressing Mode
    SSD1306_SendCommand(0x20);
    SSD1306_SendCommand(0x00); // Horizontal Addressing Mode

    // Enable Charge Pump
    SSD1306_SendCommand(0x8D);
    SSD1306_SendCommand(0x14);

    // Resume RAM Display
    SSD1306_SendCommand(0xA4);

    // Display ON
    SSD1306_SendCommand(0xAF);

    SSD1306_ClearScreen();
}

void OLED_DrawChar(uint8_t x, uint8_t page, char ch)
{
    uint8_t fontIndex = 13; // Default = Space

    // Numbers 0-9
    if(ch >= '0' && ch <= '9')
    {
        fontIndex = ch - '0';
    }

    // Dot
    else if(ch == '.')
    {
        fontIndex = 10;
    }

    // C
    else if(ch == 'C')
    {
        fontIndex = 11;
    }

    // :
    else if(ch == ':')
    {
        fontIndex = 12;
    }

    // Space
    else if(ch == ' ')
    {
        fontIndex = 13;
    }

    // Set Column Address
    SSD1306_SendCommand(0x21);
    SSD1306_SendCommand(x);
    SSD1306_SendCommand(x + 5);

    // Set Page Address
    SSD1306_SendCommand(0x22);
    SSD1306_SendCommand(page);
    SSD1306_SendCommand(page);

    // Send bitmap bytes
    for(int i = 0; i < 5; i++)
    {
        SSD1306_SendData(Font5x7[fontIndex][i]);
    }

    // Space between characters
    SSD1306_SendData(0x00);
}


// Update Display Data (No Blink)
void SSD1306_Test(void)
{
    // Reset cursor position to Page 0, Column 0
    // This allows us to overwrite existing text without flickering

    // Center X
    SSD1306_SendCommand(0x21);
    SSD1306_SendCommand(52); // Start column
    SSD1306_SendCommand(0x7F); //End column

    // Center Y
    SSD1306_SendCommand(0x22);
    SSD1306_SendCommand(3); // Start
    SSD1306_SendCommand(3); // ENd
    
    float temp = getTemp();
    char tempStr[5] = {0};

    sprintf(tempStr, "%4.1f", temp);

    for (int i = 0; tempStr[i] != '\0' ; i++)
    {
        OLED_DrawChar(52 + (i * 6), 3, tempStr[i]);
    }
    OLED_DrawChar(52 + (5 * 6), 3, 'C');

    printf("Display Success\n");
}

void displayTemp(void *param)
{
   while(1)
   {
    SSD1306_Test();
    vTaskDelay(pdMS_TO_TICKS(1000));
   } 
}