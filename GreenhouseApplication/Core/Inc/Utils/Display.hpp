/*
 * Display.hpp
 * Class related to ST7735S LCD display (160 x 128 pixels) connected to SPI2
 *
 *  Created on: Nov 23, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_UTILS_DISPLAY_HPP_
#define INC_UTILS_DISPLAY_HPP_

#include "spi.h"

class Display {
    public:
        Display();
        virtual ~Display() {}
    private:
        static HAL_StatusTypeDef lcd_send_command(uint8_t command);
        static HAL_StatusTypeDef lcd_send_data_8bit(uint8_t data);
        static HAL_StatusTypeDef lcd_send_data_16bit(uint16_t value);
        static HAL_StatusTypeDef lcd_send_init_table();
        static void lcd_set_window(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
        static void lcd_fill_box(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
        static void lcd_put_pixel(uint16_t x, uint16_t y, uint16_t color);
        static void lcd_draw_image(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t* data);

        static void change_back_light(bool state);
};

#endif /* INC_UTILS_DISPLAY_HPP_ */
