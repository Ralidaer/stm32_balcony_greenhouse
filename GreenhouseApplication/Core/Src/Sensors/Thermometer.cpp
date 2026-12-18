/*
 * Thermometer.cpp
 * Class related to DS18B20 thermometer
 *
 *  Created on: May 17, 2024
 *      Author: Wojciech Chrusciel
 */

#include "Sensors/Thermometer.hpp"
#include <cstring>
#include <algorithm>

static constexpr uint8_t DS18B20_READ_ROM            = 0x33;
static constexpr uint8_t DS18B20_MATCH_ROM           = 0x55;
static constexpr uint8_t DS18B20_SKIP_ROM            = 0xCC;

static constexpr uint8_t DS18B20_CONVERT_T           = 0x44;
static constexpr uint8_t DS18B20_READ_SCRATCHPAD     = 0xBE;
static constexpr uint8_t DS18B20_WRITE_SCRATCHPAD    = 0x4E;
static constexpr uint8_t DS18B20_COPY_SCRATCHPAD     = 0x48;

static constexpr uint8_t DS18B20_ALARM_HIGH          = 2;
static constexpr uint8_t DS18B20_ALARM_LOW           = 3;
static constexpr uint8_t DS18B20_CONFIGURATION       = 4;

static constexpr uint8_t DS18B20_RES_9_BIT_VALUE     = 0x1F;
static constexpr uint8_t DS18B20_RES_10_BIT_VALUE    = 0x3F;
static constexpr uint8_t DS18B20_RES_11_BIT_VALUE    = 0x5F;
static constexpr uint8_t DS18B20_RES_12_BIT_VALUE    = 0x7F;

static constexpr uint16_t DS18B20_CONV_TIME_9_BIT    = 94;
static constexpr uint16_t DS18B20_CONV_TIME_10_BIT   = 188;
static constexpr uint16_t DS18B20_CONV_TIME_11_BIT   = 375;
static constexpr uint16_t DS18B20_CONV_TIME_12_BIT   = 750;

// Copying the scratchpad to the EEPROM takes up to 10 ms.
static constexpr uint16_t DS18B20_EEPROM_WRITE_TIME  = 10;

static constexpr uint16_t DS18B20_BAD_MEASUREMENT    = 0x550;

static constexpr float DS18B20_BAD_VALUE             = -128.0f;

uint8_t Thermometer::s_next_id = 1;

HAL_StatusTypeDef Thermometer::init_wire()
{
    return wire_init();
}

HAL_StatusTypeDef Thermometer::read_address(uint8_t* rom_code)
{
    if (wire_reset() != HAL_OK)
    {
        TRACE_ERROR("wire_reset failed!");

        return HAL_ERROR;
    }

    wire_write(DS18B20_READ_ROM);

    for (int i = 0; i < DS18B20_ROM_CODE_SIZE; i++)
    {
        rom_code[i] = wire_read();
    }

    uint8_t crc = wire_crc(rom_code, DS18B20_ROM_CODE_SIZE - 1);
    if (rom_code[DS18B20_ROM_CODE_SIZE - 1] == crc)
    {
        return HAL_OK;
    }
    else
    {
        TRACE_ERROR("Invalid CRC!");

        return HAL_ERROR;
    }
}

Thermometer::Thermometer(const uint8_t* rom_code)
                        : Sensor(DS18B20_BAD_VALUE),
                          m_id(s_next_id++),
                          m_scratchpad{},
                          m_resolution(DS18B20_RESOLUTION_12_BIT)
{
    for (int i = 0; i < DS18B20_ROM_CODE_SIZE; i++)
    {
        this->m_address[i] = rom_code[i];
    }

    TRACE_MIN("DS18B20 added - id(%d)", m_id);
}

HAL_StatusTypeDef Thermometer::init()
{
    // Nothing to initialize
    return HAL_OK;
}

HAL_StatusTypeDef Thermometer::send_cmd(uint8_t cmd)
{
    if (wire_reset() != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - wire_reset failed!", m_id);

        return HAL_ERROR;
    }

    wire_write(DS18B20_MATCH_ROM);
    for (int i = 0; i < DS18B20_ROM_CODE_SIZE; i++)
    {
        wire_write(m_address[i]);
    }

    wire_write(cmd);

    return HAL_OK;
}

HAL_StatusTypeDef Thermometer::start_measure()
{
    return send_cmd(DS18B20_CONVERT_T);
}

HAL_StatusTypeDef Thermometer::read_scratchpad()
{
    if (send_cmd(DS18B20_READ_SCRATCHPAD) != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - Read Scratchpad failed!", m_id);

        return HAL_ERROR;
    }

    for (int i = 0; i < DS18B20_SCRATCHPAD_SIZE; i++)
    {
        m_scratchpad[i] = wire_read();
    }

    uint8_t crc = wire_crc(m_scratchpad, DS18B20_SCRATCHPAD_SIZE - 1);
    if (m_scratchpad[DS18B20_SCRATCHPAD_SIZE - 1] == crc)
    {
        return HAL_OK;
    }
    else
    {
        TRACE_ERROR("DS18B20 id(%d) - Invalid scratchpad CRC!", m_id);

        return HAL_ERROR;
    }
}

HAL_StatusTypeDef Thermometer::write_scratchpad()
{
    if (send_cmd(DS18B20_WRITE_SCRATCHPAD) != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - Write Scratchpad failed!", m_id);

        return HAL_ERROR;
    }

    wire_write(m_scratchpad[DS18B20_ALARM_HIGH]);
    wire_write(m_scratchpad[DS18B20_ALARM_LOW]);
    wire_write(m_scratchpad[DS18B20_CONFIGURATION]);

    if (send_cmd(DS18B20_COPY_SCRATCHPAD) != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - Copy Scratchpad failed!", m_id);

        return HAL_ERROR;
    }

    HAL_Delay(DS18B20_EEPROM_WRITE_TIME);

    return HAL_OK;
}

HAL_StatusTypeDef Thermometer::read_temperature()
{
    int16_t temp;

    memcpy(&temp, &m_scratchpad[0], sizeof(temp));

    if (temp == DS18B20_BAD_MEASUREMENT)
    {
        m_is_measurement_updated = false;

        return HAL_ERROR;
    }

    // Bits below the resolution are undefined, e.g. bit 0 for the 11-bit resolution.
    const int undefined_bits = (1 << (DS18B20_RESOLUTION_12_BIT - m_resolution)) - 1;
    temp = static_cast<int16_t>(temp & ~undefined_bits);

    m_is_measurement_updated = true;

    m_last_valid_measurement = temp / 16.0f;

    return HAL_OK;
}

HAL_StatusTypeDef Thermometer::set_resolution(uint8_t resolution)
{
    const uint8_t new_resolution = std::clamp(resolution,
                                              DS18B20_RESOLUTION_9_BIT,
                                              DS18B20_RESOLUTION_12_BIT);

    // The alarm thresholds are written together with the configuration, so read them first.
    if (read_scratchpad() != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - resolution not changed", m_id);

        return HAL_ERROR;
    }

    switch (new_resolution)
    {
        case DS18B20_RESOLUTION_9_BIT:
        {
            m_scratchpad[DS18B20_CONFIGURATION] = DS18B20_RES_9_BIT_VALUE;
            break;
        }
        case DS18B20_RESOLUTION_10_BIT:
        {
            m_scratchpad[DS18B20_CONFIGURATION] = DS18B20_RES_10_BIT_VALUE;
            break;
        }
        case DS18B20_RESOLUTION_11_BIT:
        {
            m_scratchpad[DS18B20_CONFIGURATION] = DS18B20_RES_11_BIT_VALUE;
            break;
        }
        case DS18B20_RESOLUTION_12_BIT:
        {
            m_scratchpad[DS18B20_CONFIGURATION] = DS18B20_RES_12_BIT_VALUE;
            break;
        }
        default:
        {
            // No other resolution available
            break;
        }
    }

    if (write_scratchpad() != HAL_OK)
    {
        return HAL_ERROR;
    }

    // Changed only now, as the conversion time depends on the resolution set in the sensor.
    m_resolution = new_resolution;

    return HAL_OK;
}

uint8_t Thermometer::get_resolution()
{
    return m_resolution;
}

void Thermometer::delay_for_temperature_conversion()
{
    switch (get_resolution())
    {
        case DS18B20_RESOLUTION_9_BIT:
        {
            HAL_Delay(DS18B20_CONV_TIME_9_BIT);
            break;
        }
        case DS18B20_RESOLUTION_10_BIT:
        {
            HAL_Delay(DS18B20_CONV_TIME_10_BIT);
            break;
        }
        case DS18B20_RESOLUTION_11_BIT:
        {
            HAL_Delay(DS18B20_CONV_TIME_11_BIT);
            break;
        }
        case DS18B20_RESOLUTION_12_BIT:
        {
            HAL_Delay(DS18B20_CONV_TIME_12_BIT);
            break;
        }
    }
}

float Thermometer::get_temperature()
{
    if (init() != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - init failed", m_id);
    }

    if (start_measure() != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - start measurement failed", m_id);

        m_is_measurement_updated = false;

        return m_last_valid_measurement;
    }

    delay_for_temperature_conversion();

    if (read_scratchpad() != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - read scratchpad failed!", m_id);

        m_is_measurement_updated = false;

        return m_last_valid_measurement;
    }

    if (read_temperature() != HAL_OK)
    {
        TRACE_ERROR("DS18B20 id(%d) - Invalid temperature read!", m_id);
    }

    if (!m_is_measurement_updated)
    {
        TRACE_WARNING("DS18B20 id(%d) - temperature not updated, failed measurement", m_id);
    }

    TRACE_MIN("DS18B20 id(%d) - temperature read = %.2f C", m_id, m_last_valid_measurement);

    return m_last_valid_measurement;
}
