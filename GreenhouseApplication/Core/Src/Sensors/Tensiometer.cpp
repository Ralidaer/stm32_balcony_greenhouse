/*
 * Tensiometer.cpp
 *
 *  Created on: May 23, 2024
 *      Author: Wojciech Chrusciel
 */

#include "Sensors/Tensiometer.hpp"

static constexpr float TENSIOMETER_BAD_VALUE         = -128.0f;
static constexpr uint32_t TENSIOMETER_ADC_RESOLUTION = 4095;
// A single conversion takes microseconds, so this is reached only when the ADC does not work.
static constexpr uint32_t TENSIOMETER_CONVERSION_TIMEOUT = 10;

uint8_t Tensiometer::s_next_id = 1;

Tensiometer::Tensiometer(ADC_HandleTypeDef &adc_handle)
                        : Sensor(TENSIOMETER_BAD_VALUE),
                          m_id(s_next_id++),
                          m_adc_handle(adc_handle)
{
    TRACE_MIN("Tensiometer added - id(%d)", m_id);
}

HAL_StatusTypeDef Tensiometer::init_adc(ADC_HandleTypeDef &hadc)
{
    return HAL_ADCEx_Calibration_Start(&hadc, ADC_SINGLE_ENDED);
}

HAL_StatusTypeDef Tensiometer::init()
{
    // Nothing to initialize
    return HAL_OK;
}

HAL_StatusTypeDef Tensiometer::start_measure()
{
    return HAL_ADC_Start(&m_adc_handle);
}

HAL_StatusTypeDef Tensiometer::read_moisture()
{
    // The ADC converts the whole sequence of channels and every sensor reads the channel
    // at the position of its id.
    const uint32_t conversions = m_adc_handle.Init.NbrOfConversion;
    uint32_t value = 0;

    for (uint32_t rank = 1; rank <= conversions; rank++)
    {
        if (HAL_ADC_PollForConversion(&m_adc_handle, TENSIOMETER_CONVERSION_TIMEOUT) != HAL_OK)
        {
            TRACE_ERROR("Tensiometer id(%d) - conversion failed", m_id);

            (void)HAL_ADC_Stop(&m_adc_handle);
            m_is_measurement_updated = false;

            return HAL_ERROR;
        }

        const uint32_t converted = HAL_ADC_GetValue(&m_adc_handle);
        if (rank == m_id)
        {
            value = converted;
        }
    }

    if (m_id > conversions)
    {
        TRACE_ERROR("Tensiometer id(%d) - no ADC channel for this sensor", m_id);

        m_is_measurement_updated = false;

        return HAL_ERROR;
    }

    float percentage = ((float)TENSIOMETER_ADC_RESOLUTION - (float)value) /
                       (float)TENSIOMETER_ADC_RESOLUTION * 100;

    m_last_valid_measurement = percentage;
    m_is_measurement_updated = true;

    return HAL_OK;
}

float Tensiometer::get_moisture()
{
    if (init() != HAL_OK)
    {
        TRACE_ERROR("Tensiometer id(%d) - init failed", m_id);
    }

    if (start_measure() != HAL_OK)
    {
        TRACE_ERROR("Tensiometer id(%d) - start measurement failed", m_id);

        m_is_measurement_updated = false;

        return m_last_valid_measurement;
    }

    if (read_moisture() != HAL_OK)
    {
        TRACE_ERROR("Tensiometer id(%d) - read measurement failed", m_id);
    }

    if (!m_is_measurement_updated)
    {
        TRACE_WARNING("Tensiometer id(%d) - moisture not updated, failed measurement", m_id);
    }

    TRACE_MIN("Tensiometer id(%d) - moisture read = %.2f%%", m_id, m_last_valid_measurement);

    return m_last_valid_measurement;
}
