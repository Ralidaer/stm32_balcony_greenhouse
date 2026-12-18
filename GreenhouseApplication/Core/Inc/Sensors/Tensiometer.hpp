/*
 * Tensiometer.hpp
 * Class related to soil moisture sensor
 *
 *  Created on: May 23, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_SENSORS_TENSIOMETER_HPP_
#define INC_SENSORS_TENSIOMETER_HPP_

#include "Sensors/Sensor.hpp"
#include "stm32l4xx.h"
#include "Utils/Trace.hpp"
#include "adc.h"

class Tensiometer : public Sensor<float> {
    public:
        Tensiometer(ADC_HandleTypeDef &adc_handle);
        virtual ~Tensiometer(){}
        HAL_StatusTypeDef init() override;
        static HAL_StatusTypeDef init_adc(ADC_HandleTypeDef &hadc);
        HAL_StatusTypeDef start_measure() override;
        HAL_StatusTypeDef read_moisture();
        float get_moisture();
    private:
        static uint8_t s_next_id;     // Id given to the next created sensor
        uint8_t m_id;
        ADC_HandleTypeDef &m_adc_handle;
};


#endif /* INC_SENSORS_TENSIOMETER_HPP_ */
