/*
 * Expander.cpp
 * Class related to MCP23S08 I/O expander connected to SPI2 (LEDs and buttons)
 *
 *  Created on: May 21, 2024
 *      Author: Wojciech Chrusciel
 */

#include "Utils/Expander.hpp"

Expander::Expander()
{
    send_message(EXPANDER_REGISTER_IN_OUT_DIR, EXPANDER_IN_OUT_DIR_CONFIG);
    send_message(EXPANDER_REGISTER_IN_PULLUP, EXPANDER_PULLUP_CONFIG);
    send_message(EXPANDER_REGISTER_CHANGE_STATE, 0x00);
    read_expander_register(EXPANDER_REGISTER_READ_STATE);
    TRACE_MIN("Expander configuration sent");
}

HAL_StatusTypeDef Expander::send_message(uint8_t target_register, uint8_t message)
{
    uint8_t spi_messages[EXPANDER_SPI_MESSAGES_NUMBER] = { EXPANDER_ADDRESS_FOR_WRITE,
                                                           target_register,
                                                           message };

    HAL_GPIO_WritePin(SPI2_EXP_CS_GPIO_Port, SPI2_EXP_CS_Pin, GPIO_PIN_RESET);
    const HAL_StatusTypeDef result =
        HAL_SPI_Transmit(&hspi2, spi_messages, EXPANDER_SPI_MESSAGES_NUMBER, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(SPI2_EXP_CS_GPIO_Port, SPI2_EXP_CS_Pin, GPIO_PIN_SET);

    if (result != HAL_OK)
    {
        TRACE_ERROR("Expander - spi transmit failed");
        return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef Expander::read_expander_register(uint8_t target_register)
{
    uint8_t spi_messages[EXPANDER_SPI_MESSAGES_NUMBER] = { EXPANDER_ADDRESS_FOR_READ,
                                                           target_register };

    HAL_GPIO_WritePin(SPI2_EXP_CS_GPIO_Port, SPI2_EXP_CS_Pin, GPIO_PIN_RESET);
    const HAL_StatusTypeDef result = HAL_SPI_TransmitReceive(
        &hspi2, spi_messages, spi_messages, EXPANDER_SPI_MESSAGES_NUMBER, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(SPI2_EXP_CS_GPIO_Port, SPI2_EXP_CS_Pin, GPIO_PIN_SET);

    if (result != HAL_OK)
    {
        TRACE_ERROR("Expander - spi transmit failed");
        return HAL_ERROR;
    }

    register_state.byte = spi_messages[2];

    return HAL_OK;
}

HAL_StatusTypeDef Expander::light_red_led(bool state)
{
    read_expander_register(EXPANDER_REGISTER_READ_STATE);
    register_state.bits.red_led = state;
    return send_message(EXPANDER_REGISTER_CHANGE_STATE, register_state.byte);
}

HAL_StatusTypeDef Expander::light_green_led(bool state)
{
    read_expander_register(EXPANDER_REGISTER_READ_STATE);
    register_state.bits.green_led = state;
    return send_message(EXPANDER_REGISTER_CHANGE_STATE, register_state.byte);
}

bool Expander::check_button_up()
{
    read_expander_register(EXPANDER_REGISTER_READ_STATE);
    return !register_state.bits.button_up;
}

bool Expander::check_button_down()
{
    read_expander_register(EXPANDER_REGISTER_READ_STATE);
    return !register_state.bits.button_down;
}
