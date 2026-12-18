/*
 * OneWire.h
 *
 *  Created on: May 18, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_PROTOCOLS_ONEWIRE_H_
#define INC_PROTOCOLS_ONEWIRE_H_

#include "main.h"
#include "usart.h"
#include "tim.h"
#include "Utils/Trace.hpp"

#ifdef __cplusplus
extern "C" {
#endif

HAL_StatusTypeDef wire_init(void);
HAL_StatusTypeDef wire_reset(void);
void wire_write(uint8_t byte);
uint8_t wire_read(void);
uint8_t wire_crc(const uint8_t* data, int len);

#ifdef __cplusplus
}
#endif

#endif /* INC_PROTOCOLS_ONEWIRE_H_ */
