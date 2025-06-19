/*
 * ATH20_Lib.h
 *
 *  Created on: Apr 20, 2025
 *      Author: eduar
 */

#ifndef ATH20_ATH20_LIB_H_
#define ATH20_ATH20_LIB_H_

#include "main.h"

/*Global defines*/
#define ATH20_Addres	((uint8_t)0x70)

#define Init_Register		((uint8_t)0xBE)
#define Status_Register		((uint8_t)0x71)
#define TrgMeasure_Register	((uint8_t)0xAC)


extern bool ATH20_Init(void);
extern void ATH20_Run(void);

#endif /* ATH20_ATH20_LIB_H_ */
