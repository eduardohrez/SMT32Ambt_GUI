/*
 * PCF8563.h
 *
 *  Created on: Jun 21, 2025
 *      Author: eduar
 */

#ifndef PCF8563_PCF8563_H_
#define PCF8563_PCF8563_H_

#include "main.h"

typedef struct
{
	uint8_t Seconds;
	uint8_t Minutes;
	uint8_t Hour;
	uint8_t Days;
	uint8_t WeekDay;
	uint8_t Month;
	uint8_t Century;
	uint8_t Years;

}PCF8563TimeDefines;


void PCF8563_Init(void);
void PCF8563_Task(void);

void PCF8563_TriggerTime(void);
void PCF8563_WriteTime(PCF8563TimeDefines TimeToWrite); /*Write Time*/

void PCF8563_Testfunct(void);


#endif /* PCF8563_PCF8563_H_ */
