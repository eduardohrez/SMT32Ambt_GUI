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


#endif /* VEML7700_LIB_VEML7700_H_ */
