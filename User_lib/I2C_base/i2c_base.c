/*
 *
 * i2c_base.c
 *
 *  Created on: Mar 16, 2025
 *      Author: eduar
 */

#include "main.h"
#include "GLB_User_Defines.h"

#define I2C_BASE_SETREAD		((uint8_t)PRJ_u8_ONE)
static I2C_HandleTypeDef *I2C_device = NULL;


void I2C_BaseInit(void)
{
	I2C_device = Get_I2C_BASE();
}


ErrorStatus I2C_BaseRead(uint8_t address,uint8_t *Buffer,uint16_t Size)
{
	ErrorStatus StatRead = ERROR;
	if( (Buffer != NULL) && (I2C_device != NULL))
	{
		address = address|I2C_BASE_SETREAD;
		if( HAL_I2C_Master_Receive(I2C_device, address, Buffer, Size, 1) == HAL_OK)
		{
			StatRead = SUCCESS;
		}
	}
	return StatRead;
}

ErrorStatus I2C_BaseWrite(uint8_t address,uint8_t *Buffer,uint16_t Size)
{
	ErrorStatus StatWrite = ERROR;
	if( (Buffer != NULL) && (I2C_device != NULL))
	{
		if( HAL_I2C_Master_Transmit(I2C_device, address, Buffer, Size, 1) == HAL_OK)
		{
			StatWrite = SUCCESS;
		}
	}
	return StatWrite;
}

//ErrorStatus I2C_BaseTransiver(uint8_t address,uint8_t *Buffer,uint16_t Size)
//{
//
//}

