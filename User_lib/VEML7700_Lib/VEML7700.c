/*
 * VEML7700.c
 *
 *  Created on: Aug 22, 2025
 *      Author: eduar
 */

#include "main.h"
#include "VEML7700.h"
#include "i2c_base.h"

/*Declare defines */
#define	 VEML7700CMD_LENGTHBYTES ((uint8_t)2)

typedef enum{
	RW = PRJ_u8_ZERO,
	W,
	R
}VEML7700_StatRW;

typedef struct
{
	uint8_t CMD_Value;
	uint8_t NameCMD;
	VEML7700_StatRW TypeCMD;
}VEML7700_CMD_I2C;


const VEML7700_CMD_I2C VEML7700_Registers[] = {
	    { ((uint8_t)0x0),  VEML7700_CMD_ALS_CONF_0, RW},
	    { ((uint8_t)0x1),  VEML7700_CMD_ALS_WH, RW},
	    { ((uint8_t)0x2),  VEML7700_CMD_ALS_WL, RW},
	    { ((uint8_t)0x3),  VEML7700_CMD_Power_saving, RW},
	    { ((uint8_t)0x4),  VEML7700_CMD_ALS, R},
	    { ((uint8_t)0x5),  VEML7700_CMD_WHITE, R},
	    { ((uint8_t)0x6),  VEML7700_CMD_ALS_INT, R},
	    { ((uint8_t)0x7),  VEML7700_CMD_ID, R},
};

/*Declare functions*/
static ErrorStatus VEML7700ReadCmd(uint8_t CMD,uint8_t* Buffer);
static ErrorStatus VEML7700WriteCmd(uint8_t CMD,uint8_t* Buffer);


static ErrorStatus VEML7700ReadCmd(uint8_t CMD,uint8_t* Buffer)
{
	ErrorStatus StatusError = ERROR;
	if( (CMD < GLB_Usr_Array_Size_uint8(VEML7700_Registers)) && (Buffer != NULL) )
	{
		if(I2C_BaseWrite(VEML7700_ADDRES, Buffer, VEML7700CMD_LENGTHBYTES) == SUCCESS)
		{
			StatusError = I2C_BaseRead(VEML7700_ADDRES, Buffer, VEML7700CMD_LENGTHBYTES);
		}

	}
	return StatusError ;
}

static ErrorStatus VEML7700WriteCmd(uint8_t CMD,uint8_t* Buffer)
{
	ErrorStatus StatusError = ERROR;
	if( (CMD < GLB_Usr_Array_Size_uint8(VEML7700_Registers)) && (Buffer != NULL)   )
	{
		StatusError = I2C_BaseWrite(VEML7700_ADDRES, Buffer, VEML7700CMD_LENGTHBYTES);

	}
	return StatusError;
}
