/*
 * Expander.hpp
 * Class related to MCP23S08 I/O expander connected to SPI2 (LEDs and buttons)
 *
 *  Created on: May 21, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_UTILS_EXPANDER_HPP_
#define INC_UTILS_EXPANDER_HPP_

#include "spi.h"
#include "Utils/Trace.hpp"

#define EXPANDER_ADDRESS_FOR_WRITE      0x40
#define EXPANDER_ADDRESS_FOR_READ       0x41

#define EXPANDER_IN_OUT_DIR_CONFIG      0xC0
#define EXPANDER_PULLUP_CONFIG          0xC0

#define EXPANDER_REGISTER_IN_OUT_DIR    0x00  //IODIR
#define EXPANDER_REGISTER_IN_POLARITY   0x01  //IPOL
#define EXPANDER_REGISTER_INT_PINS      0x02  //GPINTEN
#define EXPANDER_REGISTER_INT_DEFVAL    0x03  //DEFVAL
#define EXPANDER_REGISTER_INT_COND      0x04  //INTCON
#define EXPANDER_REGISTER_CONFIG        0x05  //IOCON
#define EXPANDER_REGISTER_IN_PULLUP     0x06  //GPPU
#define EXPANDER_REGISTER_INT_FLAG      0x07  //INTF
#define EXPANDER_REGISTER_INT_CAPTURE   0x08  //INTCAP
#define EXPANDER_REGISTER_READ_STATE    0x09  //GPIO
#define EXPANDER_REGISTER_CHANGE_STATE  0x0A  //OLAT

#define EXPANDER_SPI_MESSAGES_NUMBER    3


class Expander {
    public:
        Expander();
        virtual ~Expander() {}
        static HAL_StatusTypeDef light_red_led(bool state);
        static HAL_StatusTypeDef light_green_led(bool state);
        static bool check_button_up();
        static bool check_button_down();

    private:
        union
        {
            struct
            {
                uint8_t red_led : 1;
                uint8_t green_led : 1;
                uint8_t pin2 : 1;
                uint8_t pin3 : 1;
                uint8_t pin4 : 1;
                uint8_t pin5 : 1;
                uint8_t button_up : 1;
                uint8_t button_down : 1;
            } bits;
            uint8_t byte;
        } inline static register_state;
        static HAL_StatusTypeDef send_message(uint8_t target_register, uint8_t message);
        static HAL_StatusTypeDef read_expander_register(uint8_t target_register);
};

#endif /* INC_UTILS_EXPANDER_HPP_ */
