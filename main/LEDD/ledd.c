#include "ledd.h"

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
    .scl_io_num = GPIO_NUM_33,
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

    // Clear all RAM
    for(int i = 0; i < (128 * 8); i++)
    {
        SSD1306_SendData(0x00);
    }
}



// OLED Init + Display GOBI
void SSD1306_Test(void)
{
    // Display OFF
    SSD1306_SendCommand(0xAE);

    // Enable Charge Pump
    SSD1306_SendCommand(0x8D);
    SSD1306_SendCommand(0x14);

    // Resume RAM Display
    SSD1306_SendCommand(0xA4);

    // Display ON
    SSD1306_SendCommand(0xAF);


    // Clear Screen FIRST
    SSD1306_ClearScreen();


    // AFTER clear, reset cursor position

    // Set Column Address
    SSD1306_SendCommand(0x21);
    SSD1306_SendCommand(0x00);
    SSD1306_SendCommand(0x7F);

    // Set Page Address
    SSD1306_SendCommand(0x22);
    SSD1306_SendCommand(0x00);
    SSD1306_SendCommand(0x00);


    // G
    uint8_t G[5] = {
        0x7E,
        0x81,
        0x91,
        0x91,
        0x72
    };

    // O
    uint8_t O[5] = {
        0x7E,
        0x81,
        0x81,
        0x81,
        0x7E
    };

    // B
    uint8_t B[5] = {
        0xFF,
        0x91,
        0x91,
        0x91,
        0x6E
    };

    // I
    uint8_t I[5] = {
        0x81,
        0x81,
        0xFF,
        0x81,
        0x81
    };


    // Draw G
    for(int i = 0; i < 5; i++)
    {
        SSD1306_SendData(G[i]);
    }

    SSD1306_SendData(0x00);


    // Draw O
    for(int i = 0; i < 5; i++)
    {
        SSD1306_SendData(O[i]);
    }

    SSD1306_SendData(0x00);


    // Draw B
    for(int i = 0; i < 5; i++)
    {
        SSD1306_SendData(B[i]);
    }

    SSD1306_SendData(0x00);


    // Draw I
    for(int i = 0; i < 5; i++)
    {
        SSD1306_SendData(I[i]);
    }

    SSD1306_SendData(0x00);

    printf("Display Success\n");
}