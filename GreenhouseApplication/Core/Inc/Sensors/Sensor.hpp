/*
 * Sensor.hpp
 * Base class of the sensors, which keeps the last valid measurement
 *
 *  Created on: May 23, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_SENSORS_SENSOR_HPP_
#define INC_SENSORS_SENSOR_HPP_

#include "stm32l4xx.h"

template<typename T>
class Sensor {
    public:
        Sensor(): m_is_measurement_updated(false), m_last_valid_measurement()
        {
            /* Nothing to do */
        }
        explicit Sensor(T initial_measurement): m_is_measurement_updated(false), m_last_valid_measurement(initial_measurement)
        {
            /* Nothing to do */
        }
        virtual ~Sensor() { /* Nothing to do */ }
        virtual HAL_StatusTypeDef init() = 0;
        virtual HAL_StatusTypeDef start_measure() = 0;
    protected:
        bool m_is_measurement_updated;
        T m_last_valid_measurement;
};

#endif /* INC_SENSORS_SENSOR_HPP_ */
