/*
 * mainCpp.cpp
 * C++ part of the application: initializes the sensors, the expander and the display
 *
 *  Created on: May 19, 2024
 *      Author: Wojciech Chrusciel
 */

#include "mainCpp.h"
#include "Utils/Configuration.hpp"
#include "Utils/Trace.hpp"
#include "Sensors/Thermometer.hpp"
#include "Sensors/Tensiometer.hpp"
#include "Utils/Expander.hpp"
#include "Utils/Display.hpp"

// Every tensiometer reads the ADC channel at the position of its id in the sequence (see adc.c).
static constexpr int TENSIOMETERS_NUMBER = 8;

void main_cpp()
{
    HAL_Delay(500);

    TRACE_MIN("Starting system");

    TRACE_MIN("Initializing thermometers");
    Thermometer *thermometer1 = new Thermometer(DS18B20_FIRST_ROM_CODE);
    Thermometer *thermometer2 = new Thermometer(DS18B20_SECOND_ROM_CODE);

    if (Thermometer::init_wire() != HAL_OK)
    {
        TRACE_ERROR("Initializing thermometers failed!");
    }
    thermometer1->set_resolution(DS18B20_RESOLUTION_11_BIT);
    thermometer2->set_resolution(DS18B20_RESOLUTION_11_BIT);

    (void)thermometer1->get_temperature();
    (void)thermometer2->get_temperature();

    TRACE_MIN("Initializing tensiometers");
    Tensiometer *tensiometers[TENSIOMETERS_NUMBER];
    for (auto &tensiometer : tensiometers)
    {
        tensiometer = new Tensiometer(hadc1);
    }

    if (Tensiometer::init_adc(hadc1) != HAL_OK)
    {
        TRACE_ERROR("Initializing tensiometers failed!");
    }

    for (auto *tensiometer : tensiometers)
    {
        (void)tensiometer->get_moisture();
    }

    TRACE_MIN("Initializing i/o expander");
    Expander expander;

    TRACE_MIN("Initializing LCD display");
    Display display;

    while (1)
    {
        expander.light_red_led(true);
        HAL_Delay(1000);
        expander.light_red_led(false);
        HAL_Delay(1000);

        TRACE_MIN("Is button up pressed? - %d", expander.check_button_up());

        /*
        (void)thermometer1->get_temperature();
        (void)tensiometers[0]->get_moisture();
         */
    }
}
