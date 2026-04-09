#include "MAX7219.h"

static const char *TAG2= "NUMBER";

extern spi_device_handle_t spi;

spi_transaction_t TX =
{
    .flags = SPI_TRANS_USE_TXDATA,
    .length = 16,
};


void MAX7219_SendData(uint8_t adress, uint8_t dat)
{
    TX.tx_data[0] = adress;
    TX.tx_data[1] = dat;

    spi_device_transmit(spi, &TX);
}

void MAX7219_Clear(void)
{
    for (uint8_t i = 1; i <= 8; i++)
    {
        MAX7219_SendData(i, 0x0f);
    }
}

void MAX7219_Number(volatile long num)
{
    uint8_t i = 0;
    bool neg = false;
   
    MAX7219_Clear();
    if (num < 0)
    {
        neg = true;
        num = num * (-1);
    }

    do
    {
        MAX7219_SendData(++i, num % 10);
        ESP_LOGI(TAG2, "NUM = %d\n", num);
        num /= 10;
        
    } while (num);
    if (neg && num == 0)
    {
        MAX7219_SendData(++i, 0xA);
    }
}