/*
 * mainCpp.h
 *
 *  Created on: May 19, 2024
 *      Author: Wojciech Chrusciel
 */

#ifndef INC_MAINCPP_H_
#define INC_MAINCPP_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Entry point of the C++ application, called from main() once the peripherals are initialized.
 * The header contains only C declarations, so that main.c can include it. */
void main_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* INC_MAINCPP_H_ */
