#include "display.h"

#if DISPLAY_USE_SPI

#include "main.h"
#include "spi.h"

extern SPI_HandleTypeDef hspi1;

/* ===== PIN CONFIG ===== */
#define TFT_CS_PORT   GPIOA
#define TFT_CS_PIN    GPIO_PIN_4

#define TFT_DC_PORT   GPIOA
#define TFT_DC_PIN    GPIO_PIN_1

#define TFT_RST_PORT  GPIOA
#define TFT_RST_PIN   GPIO_PIN_0

/* ===== LOW LEVEL ===== */

static void TFT_Select(void)
{
    HAL_GPIO_WritePin(TFT_CS_PORT, TFT_CS_PIN, GPIO_PIN_RESET);
}

static void TFT_Unselect(void)
{
    HAL_GPIO_WritePin(TFT_CS_PORT, TFT_CS_PIN, GPIO_PIN_SET);
}

static void TFT_CommandMode(void)
{
    HAL_GPIO_WritePin(TFT_DC_PORT, TFT_DC_PIN, GPIO_PIN_RESET);
}

static void TFT_DataMode(void)
{
    HAL_GPIO_WritePin(TFT_DC_PORT, TFT_DC_PIN, GPIO_PIN_SET);
}

static void TFT_WriteCommand(uint8_t cmd)
{
    TFT_CommandMode();
    TFT_Select();
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    TFT_Unselect();
}

static void TFT_WriteData(uint8_t *data, uint16_t size)
{
    TFT_DataMode();
    TFT_Select();
    HAL_SPI_Transmit(&hspi1, data, size, 100);
    TFT_Unselect();
}

static void TFT_Reset(void)
{
    HAL_GPIO_WritePin(TFT_RST_PORT, TFT_RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(50);
    HAL_GPIO_WritePin(TFT_RST_PORT, TFT_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(50);
}

/* ===== DRIVER ===== */

void display_init(void)
{
    TFT_Reset();

    TFT_WriteCommand(0x01);
    HAL_Delay(150);

    TFT_WriteCommand(0x11);
    HAL_Delay(150);

    TFT_WriteCommand(0x29);
}

static void TFT_SetAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    uint8_t data[4];

    TFT_WriteCommand(0x2A);
    data[0] = x0 >> 8;
    data[1] = x0 & 0xFF;
    data[2] = x1 >> 8;
    data[3] = x1 & 0xFF;
    TFT_WriteData(data, 4);

    TFT_WriteCommand(0x2B);
    data[0] = y0 >> 8;
    data[1] = y0 & 0xFF;
    data[2] = y1 >> 8;
    data[3] = y1 & 0xFF;
    TFT_WriteData(data, 4);

    TFT_WriteCommand(0x2C);
}

void display_fill_color(uint16_t color)
{
    uint8_t data[2] = {color >> 8, color & 0xFF};

    TFT_SetAddrWindow(0, 0, 239, 239);

    TFT_DataMode();
    TFT_Select();

    for (uint32_t i = 0; i < (240 * 240); i++)
    {
        HAL_SPI_Transmit(&hspi1, data, 2, 100);
    }

    TFT_Unselect();
}

void display_draw_pixel(uint16_t x, uint16_t y, uint16_t color)
{
    uint8_t data[2] = {color >> 8, color & 0xFF};

    TFT_SetAddrWindow(x, y, x, y);
    TFT_WriteData(data, 2);
}

#else

/* ===== SAFE DUMMY (NO SPI, NO ERRORS) ===== */

void display_init(void) {}
void display_fill_color(uint16_t color) {}
void display_draw_pixel(uint16_t x, uint16_t y, uint16_t color) {}

#endif
