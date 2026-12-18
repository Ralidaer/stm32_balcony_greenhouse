/*
 * Configuration.hpp
 *
 *  Created on: May 21, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_UTILS_CONFIGURATION_HPP_
#define INC_UTILS_CONFIGURATION_HPP_

#include <cstdint>
#include "Sensors/Thermometer.hpp"

static constexpr uint8_t DS18B20_FIRST_ROM_CODE[DS18B20_ROM_CODE_SIZE] =
    {0x28, 0xC3, 0xE3, 0x01, 0x00, 0x00, 0x00, 0xC3};
static constexpr uint8_t DS18B20_SECOND_ROM_CODE[DS18B20_ROM_CODE_SIZE] =
    {0x28, 0x04, 0x6E, 0x76, 0xE0, 0x01, 0x3C, 0xCE};

#endif /* INC_UTILS_CONFIGURATION_HPP_ */
