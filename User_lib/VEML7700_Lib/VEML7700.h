/*
 * VEML7700.h
 *
 *  Created on: Aug 22, 2025
 *      Author: eduar
 */

#ifndef VEML7700_LIB_VEML7700_H_
#define VEML7700_LIB_VEML7700_H_

#include "main.h"

#define VEML7700_ADDRES 	((uint8_t)0x20)


/*--------- DEFINES FOR ALS_CONF_0 ---------*/
#define VEML7700_CMD_ALS_CONF_0  ((uint8_t)0)
#define VEML7700_MASK_ALS_GAIN ((uint8_t)0x1800)
/*10 Reserved*/
#define VEML7700_MASK_ALS_IT ((uint8_t)0x3c0)
#define VEML7700_MASK_ALS_PERS ((uint8_t)0x30)
/*3:2 Reserved */
#define VEML7700_MASK_ALS_INT_EN ((uint8_t)0x2)
#define VEML7700_MASK_ALS_SD ((uint8_t)0x1)


/*--------- DEFINES FOR ALS_WH ---------*/
#define VEML7700_CMD_ALS_WH  ((uint8_t)1)


/*--------- DEFINES FOR ALS_WL ---------*/
#define VEML7700_CMD_ALS_WL  ((uint8_t)2)


/*--------- DEFINES FOR Power_saving ---------*/
#define VEML7700_CMD_Power_saving  ((uint8_t)3)
#define VEML7700_MASK_PSM ((uint8_t)0x6)
#define VEML7700_MASK_PSM_EN ((uint8_t)0x1)


/*--------- DEFINES FOR ALS ---------*/
#define VEML7700_CMD_ALS  ((uint8_t)4)


/*--------- DEFINES FOR WHITE ---------*/
#define VEML7700_CMD_WHITE  ((uint8_t)5)


/*--------- DEFINES FOR ALS_INT ---------*/
#define VEML7700_CMD_ALS_INT  ((uint8_t)6)
#define VEML7700_MASK_int_th_low ((uint8_t)0x8000)
#define VEML7700_MASK_int_th_hig ((uint8_t)0x4000)
/*13:0 Reserved*/


/*--------- DEFINES FOR ID ---------*/
#define VEML7700_CMD_ID  ((uint8_t)7)
#define VEML7700_MASK_address_op ((uint8_t)0xff00)
#define VEML7700_MASK_Device_ID ((uint8_t)0xff)

/*Global Enum*/
typedef enum
{
	G_X1 = PRJ_u8_ZERO,
	G_X_2,
	G_X_1_8,
	G_X_1_4
}EN_ALS_GAIN;


typedef enum
{
	IT_25 	= 0b1100,
	IT_50 	= 0b1000,
	IT_100 	= 0b0000,
	IT_200 	= 0b0001,
	IT_400 	= 0b0010,
	IT_800 	= 0b0011,
}EN_ALS_IT;

typedef enum
{
	PERS_1 	= PRJ_u8_ZERO,
	PERS_2,
	PERS_4,
	PERS_8,
}EN_ALS_PERS;


typedef enum
{
	INT_DIS 	= PRJ_u8_ZERO,
	INT_ENA,
}EN_ALS_INT;

typedef enum
{
	SD_ON 	= PRJ_u8_ZERO,
	SD_OFF,
}EN_ALS_SD;
/* Global structures */

typedef struct
{
	EN_ALS_GAIN ALS_GAIN;
	EN_ALS_IT   ALS_IT;
	EN_ALS_PERS ALS_PERS;
	EN_ALS_INT  ALS_INT;
	EN_ALS_SD   ALS_SD;
}St_VEML_CONF;

extern void VEML_INIT(void);

extern void VEML_RUN(void);

extern void VEML_Config(St_VEML_CONF ConfigSens);

#endif /* VEML7700_LIB_VEML7700_H_ */
