/*
 * Trace.hpp
 * Messages printed through printf() to USART2, the virtual COM port of the ST-LINK
 *
 *  Created on: May 13, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_UTILS_TRACE_HPP_
#define INC_UTILS_TRACE_HPP_

#include <stdio.h>
#include "stm32l4xx_hal.h"

#define TRACE_STRINGIFY(x)              #x
#define TRACE_EXPAND_AND_STRINGIFY(x)   TRACE_STRINGIFY(x)

#define TRACE_LOCATION  "[" __FILE_NAME__ " - " TRACE_EXPAND_AND_STRINGIFY(__LINE__) "]:"

/* The message has to be a string literal. The arguments are formatted like in printf(). */
#define TRACE_MIN(message, ...)     printf(message "\r\n", ##__VA_ARGS__)
#define TRACE_FULL(message, ...)    printf(TRACE_LOCATION message "\r\n", ##__VA_ARGS__)
#define TRACE_ERROR(message, ...)   printf(TRACE_LOCATION "[ERROR]------" message "\r\n", ##__VA_ARGS__)
#define TRACE_WARNING(message, ...) printf(TRACE_LOCATION "[WARNING]----" message "\r\n", ##__VA_ARGS__)

#endif /* INC_UTILS_TRACE_HPP_ */
