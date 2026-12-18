/*
 * Display.cpp
 * Class related to ST7735S LCD display (160 x 128 pixels) connected to SPI2
 *
 *  Created on: Nov 23, 2024
 *      Author: Wojciech Chrusciel
 */

#include "Utils/Display.hpp"
#include "Utils/ForbotLogo.hpp"
#include "Utils/Trace.hpp"

#define ST7735S_SLPOUT          0x11
#define ST7735S_DISPOFF         0x28
#define ST7735S_DISPON          0x29
#define ST7735S_CASET           0x2A
#define ST7735S_RASET           0x2B
#define ST7735S_RAMWR           0x2C
#define ST7735S_MADCTL          0x36
#define ST7735S_COLMOD          0x3A
#define ST7735S_FRMCTR1         0xB1
#define ST7735S_FRMCTR2         0xB2
#define ST7735S_FRMCTR3         0xB3
#define ST7735S_INVCTR          0xB4
#define ST7735S_PWCTR1          0xC0
#define ST7735S_PWCTR2          0xC1
#define ST7735S_PWCTR3          0xC2
#define ST7735S_PWCTR4          0xC3
#define ST7735S_PWCTR5          0xC4
#define ST7735S_VMCTR1          0xC5
#define ST7735S_GAMCTRP1        0xE0
#define ST7735S_GAMCTRN1        0xE1

#define LCD_OFFSET_X            1
#define LCD_OFFSET_Y            2

#define BLACK                   0x0000
#define RED                     0xF800
#define GREEN                   0x07E0
#define BLUE                    0x001F
#define YELLOW                  0xFFE0
#define MAGENTA                 0xF81F
#define CYAN                    0x07FF
#define WHITE                   0xFFFF

#define CMD_INIT(x)             ((x) | 0x100)

static const uint16_t init_table[] =
{
    CMD_INIT(ST7735S_FRMCTR1), 0x01, 0x2c, 0x2d,
    CMD_INIT(ST7735S_FRMCTR2), 0x01, 0x2c, 0x2d,
    CMD_INIT(ST7735S_FRMCTR3), 0x01, 0x2c, 0x2d, 0x01, 0x2c, 0x2d,
    CMD_INIT(ST7735S_INVCTR), 0x07,
    CMD_INIT(ST7735S_PWCTR1), 0xa2, 0x02, 0x84,
    CMD_INIT(ST7735S_PWCTR2), 0xc5,
    CMD_INIT(ST7735S_PWCTR3), 0x0a, 0x00,
    CMD_INIT(ST7735S_PWCTR4), 0x8a, 0x2a,
    CMD_INIT(ST7735S_PWCTR5), 0x8a, 0xee,
    CMD_INIT(ST7735S_VMCTR1), 0x0e,
    CMD_INIT(ST7735S_GAMCTRP1), 0x0f, 0x1a, 0x0f, 0x18, 0x2f, 0x28, 0x20, 0x22,
                         0x1f, 0x1b, 0x23, 0x37, 0x00, 0x07, 0x02, 0x10,
    CMD_INIT(ST7735S_GAMCTRN1), 0x0f, 0x1b, 0x0f, 0x17, 0x33, 0x2c, 0x29, 0x2e,
                         0x30, 0x30, 0x39, 0x3f, 0x00, 0x07, 0x03, 0x10,
    CMD_INIT(0xf0), 0x01,
    CMD_INIT(0xf6), 0x00,
    CMD_INIT(ST7735S_COLMOD), 0x05,
    CMD_INIT(ST7735S_MADCTL), 0xa0,
};

Display::Display()
{
    change_back_light(true);

    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(100);

    lcd_send_init_table();

    HAL_Delay(200);

    lcd_send_command(ST7735S_SLPOUT);
    HAL_Delay(120);

    lcd_send_command(ST7735S_DISPON);

    lcd_fill_box(0, 0, 160, 16, RED);
    lcd_fill_box(0, 16, 160, 16, GREEN);
    lcd_fill_box(0, 32, 160, 16, BLUE);
    lcd_fill_box(0, 48, 160, 16, YELLOW);
    lcd_fill_box(0, 64, 160, 16, MAGENTA);
    lcd_fill_box(0, 80, 160, 16, CYAN);
    lcd_fill_box(0, 96, 160, 16, WHITE);
    lcd_fill_box(0, 112, 160, 16, BLACK);

    for (int i = 0; i < 128; i++)
    {
        lcd_put_pixel(i,  i, RED);
        lcd_put_pixel(127 - i,  i, RED);
    }

    lcd_draw_image(35, 20, FORBOT_LOGO_WIDTH, FORBOT_LOGO_HEIGHT, forbot_logo);
}

HAL_StatusTypeDef Display::lcd_send_command(uint8_t command)
{
    HAL_StatusTypeDef result = HAL_OK;

    HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SPI2_LCD_CS_GPIO_Port, SPI2_LCD_CS_Pin, GPIO_PIN_RESET);

    if (HAL_SPI_Transmit(&hspi2, &command, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        TRACE_ERROR("LCD display - spi command transmit failed");
        result = HAL_ERROR;
    }

    HAL_GPIO_WritePin(SPI2_LCD_CS_GPIO_Port, SPI2_LCD_CS_Pin, GPIO_PIN_SET);

    return result;
}

HAL_StatusTypeDef Display::lcd_send_data_8bit(uint8_t data)
{
    HAL_StatusTypeDef result = HAL_OK;

    HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(SPI2_LCD_CS_GPIO_Port, SPI2_LCD_CS_Pin, GPIO_PIN_RESET);

    if (HAL_SPI_Transmit(&hspi2, &data, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        TRACE_ERROR("LCD display - spi data transmit failed");
        result = HAL_ERROR;
    }

    HAL_GPIO_WritePin(SPI2_LCD_CS_GPIO_Port, SPI2_LCD_CS_Pin, GPIO_PIN_SET);

    return result;
}

HAL_StatusTypeDef Display::lcd_send_data_16bit(uint16_t value)
{
    HAL_StatusTypeDef result = HAL_OK;

    if (lcd_send_data_8bit(static_cast<uint8_t>(value >> 8)) != HAL_OK)
    {
        result = HAL_ERROR;
    }

    if (lcd_send_data_8bit(static_cast<uint8_t>(value)) != HAL_OK)
    {
        result = HAL_ERROR;
    }

    return result;
}

HAL_StatusTypeDef Display::lcd_send_init_table()
{
    HAL_StatusTypeDef result = HAL_OK;

    for (auto value : init_table)
    {
        // Commands are marked with bit 8, which is not sent.
        if (value & 0x100)
        {
            if (lcd_send_command(static_cast<uint8_t>(value)) != HAL_OK)
            {
                result = HAL_ERROR;
            }
        }
        else
        {
            if (lcd_send_data_8bit(static_cast<uint8_t>(value)) != HAL_OK)
            {
                result = HAL_ERROR;
            }
        }
    }

    return result;
}

void Display::lcd_set_window(uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
    lcd_send_command(ST7735S_CASET);
    lcd_send_data_16bit(LCD_OFFSET_X + x);
    lcd_send_data_16bit(LCD_OFFSET_X + x + width - 1);

    lcd_send_command(ST7735S_RASET);
    lcd_send_data_16bit(LCD_OFFSET_Y + y);
    lcd_send_data_16bit(LCD_OFFSET_Y + y + height- 1);
}

void Display::lcd_fill_box(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color)
{
    lcd_set_window(x, y, width, height);

    lcd_send_command(ST7735S_RAMWR);
    for (uint32_t i = 0; i < static_cast<uint32_t>(width) * height; i++)
    {
        lcd_send_data_16bit(color);
    }
}

void Display::lcd_put_pixel(uint16_t x, uint16_t y, uint16_t color)
{
    lcd_fill_box(x, y, 1, 1, color);
}

void Display::lcd_draw_image(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t* data)
{
    lcd_set_window(x, y, width, height);

    lcd_send_command(ST7735S_RAMWR);
    HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(SPI2_LCD_CS_GPIO_Port, SPI2_LCD_CS_Pin, GPIO_PIN_RESET);
    // The HAL takes a non-const buffer, although it only reads it when transmitting.
    HAL_SPI_Transmit(&hspi2, const_cast<uint8_t*>(data), static_cast<uint16_t>(width * height * 2), HAL_MAX_DELAY);
    HAL_GPIO_WritePin(SPI2_LCD_CS_GPIO_Port, SPI2_LCD_CS_Pin, GPIO_PIN_SET);
}

void Display::change_back_light(bool state)
{
    if (state)
    {
        HAL_GPIO_WritePin(LCD_BACK_LIGHT_GPIO_Port, LCD_BACK_LIGHT_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(LCD_BACK_LIGHT_GPIO_Port, LCD_BACK_LIGHT_Pin, GPIO_PIN_RESET);
    }
}
