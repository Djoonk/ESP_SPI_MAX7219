#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "sdkconfig.h"
#include <stdbool.h>
#include "MAX7219.h"

#define SPI2             SPI2_HOST
#define PIN_NUM_SCLK     22
#define PIN_NUM_MOSI     23
#define PIN_NUM_CS       18

static const char *TAG = "SPI2";
esp_err_t ret;
spi_device_handle_t spi;

void app_main(void)
{
    esp_log_level_set("SPI", ESP_LOG_INFO);


    spi_bus_config_t buscfg =
    {
        .sclk_io_num = PIN_NUM_SCLK,
        .mosi_io_num = PIN_NUM_MOSI,
        .miso_io_num = -1,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2, &buscfg, SPI_DMA_DISABLED));

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 1 * 1000 * 1000,     //Clock out at 10 MHz
        .mode = 0,                              //SPI mode 0
        .spics_io_num = PIN_NUM_CS,             //CS pin
        .queue_size = 7,                        //We want to be able to queue 7 transactions at a time
    };
    //Attach the device () to the SPI bus
    ret = spi_bus_add_device(SPI2, &devcfg, &spi);
    if (ret == ESP_OK)
    {
        ESP_LOGI(TAG, "Прилад SPI додано успішно!\n");
    }else{ESP_LOGI(TAG, "Помилка додавання приладу на шину SPI\n");}
    //------------------------------------------------------------------
    // SendData(spi, DISPLAY_TEST, 0x00); // вимикаємо тестовий режим
    MAX7219_SendData(SHUTDOWN, SHUTDOWN_MODE);             //вимикаємо індікатор
    MAX7219_SendData(SCAN_LIMIT, 0x07);                    // кількість задіяних розрядів
    MAX7219_SendData(DECODE_MODE, DECODE_FOR_DIGIT_7_0);   // режим декодування    
    MAX7219_SendData(INTENSITY, 0x01);                     // Яскравість (0x00 - 0x0F)
    MAX7219_SendData(SHUTDOWN, NORMAL_OPERATION);          //вмикаємо індікатор
    MAX7219_Clear();

    MAX7219_Number(-1234567);
    while (1) 
    {
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}