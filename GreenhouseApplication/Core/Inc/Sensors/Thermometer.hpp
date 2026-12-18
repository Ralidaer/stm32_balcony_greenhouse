/*
 * Thermometer.hpp
 * Class related to DS18B20 thermometer
 *
 *  Created on: May 17, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_SENSORS_THERMOMETER_HPP_
#define INC_SENSORS_THERMOMETER_HPP_

#include "Sensors/Sensor.hpp"
#include "stm32l4xx.h"
#include "Protocols/OneWire.h"
#include "Utils/Trace.hpp"

static constexpr uint8_t DS18B20_ROM_CODE_SIZE       = 8;
static constexpr uint8_t DS18B20_SCRATCHPAD_SIZE     = 9;

static constexpr uint8_t DS18B20_RESOLUTION_9_BIT    = 9;
static constexpr uint8_t DS18B20_RESOLUTION_10_BIT   = 10;
static constexpr uint8_t DS18B20_RESOLUTION_11_BIT   = 11;
static constexpr uint8_t DS18B20_RESOLUTION_12_BIT   = 12;

class Thermometer : public Sensor<float> {
    public:
        Thermometer(const uint8_t* rom_code);
        virtual ~Thermometer(){}
        HAL_StatusTypeDef init() override;
        static HAL_StatusTypeDef init_wire();
        static HAL_StatusTypeDef read_address(uint8_t* rom_code);
        HAL_StatusTypeDef send_cmd(uint8_t cmd);
        HAL_StatusTypeDef start_measure() override;
        HAL_StatusTypeDef read_scratchpad();
        HAL_StatusTypeDef write_scratchpad();
        HAL_StatusTypeDef read_temperature();
        HAL_StatusTypeDef set_resolution(uint8_t resolution);
        uint8_t get_resolution();
        float get_temperature();
        void delay_for_temperature_conversion();
    private:
        static uint8_t s_next_id;     // Id given to the next created sensor
        uint8_t m_id;
        uint8_t m_address[DS18B20_ROM_CODE_SIZE];
        uint8_t m_scratchpad[DS18B20_SCRATCHPAD_SIZE];
        uint8_t m_resolution;
};

#endif /* INC_SENSORS_THERMOMETER_HPP_ */
