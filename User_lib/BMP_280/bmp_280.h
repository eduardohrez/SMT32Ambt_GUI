/*
 * bmp_280.h
 *
 *  Created on: 11 sep. 2023
 *      Author: eduar
 */

#ifndef BMP280_BMP_280_H_
#define BMP280_BMP_280_H_

#include "main.h"

/*Defines for bmp280*/
#define BMP280_ID_RET	((uint8_t)0x58)

#define BMP280_ADDRESS	((uint8_t)0xEC)

/*general defines */

#define True 	((uint8_t)1)
#define False	((uint8_t)0)
/*Type_Def*/
typedef uint8_t BMP280_Config;

/*Enum conf*/
enum use_Case
{
	low_power = 0, 		/*Normal*/
	dynamic,			/*Normal*/
	weather_monitoring, /*Forced*/
	Elevator,			/*Normal*/
	Drop_detection,		/*Normal*/
	Indoor_navigation	/*Normal*/
};

extern void BMP_280_initVariables(void);
extern uint8_t init_BMP280(void);

extern uint8_t 	BMP280_Configure_Mode(BMP280_Config Mode_conf);
extern int32_t	BMP280_Read_Temperature(void);
extern uint32_t	BMP280_Read_pression(void);




#endif /* BMP280_BMP_280_H_ */
