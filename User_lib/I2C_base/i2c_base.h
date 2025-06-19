/*
 * i2c_base.h
 *
 *  Created on: Mar 16, 2025
 *      Author: eduar
 */

#ifndef I2C_BASE_I2C_BASE_H_
#define I2C_BASE_I2C_BASE_H_

#include "main.h"

void I2C_BaseInit(void);

ErrorStatus I2C_BaseRead(uint8_t address,uint8_t *Buffer,uint16_t Size);
ErrorStatus I2C_BaseWrite(uint8_t address,uint8_t *Buffer,uint16_t Size);
ErrorStatus I2C_BaseTransiver(uint8_t address,uint8_t *Buffer,uint16_t Size);

#endif /* I2C_BASE_I2C_BASE_H_ */
