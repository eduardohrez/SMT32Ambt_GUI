/*
 * PCF8563.h
 *
 *  Created on: Jun 21, 2025
 *      Author: eduar
 */

#ifndef PCF8563_PCF8563_H_
#define PCF8563_PCF8563_H_

#include "main.h"

/*Implement enum*/
typedef enum FreqOut
{
	Frq32kHz = PRJ_u8_ZERO,
	Frq1kHz,
	Frq32Hz,
	Frq1Hz,
	FrqOff
} PCF8563_FreqOut;

typedef enum
{
	NoData = PRJ_u8_ZERO,
	InProcessData,
	ReadyData
} PCF8563_StatusRead;

typedef struct
{
	bool IsOut;
	PCF8563_FreqOut Freq;
}OutClockStatus;


typedef struct
{
	bool Integrity;
	uint8_t Seconds;
	uint8_t Minutes;
	uint8_t Hour;
	uint8_t Days;
	uint8_t WeekDay;
	uint8_t Month;
	uint8_t Century;
	uint8_t Years;
	OutClockStatus StatOutClck;
}PCF8563TimeDefines;


extern void PCF8563_Init(void);
extern void PCF8563_Task(void);

extern void PCF8563_TriggerTime(void);
extern void PCF8563_WriteTime(PCF8563TimeDefines TimeToWrite); /*Write Time*/

/*Functions for extern clock */
extern PCF8563_StatusRead PCF8563ReadSetOutClk(OutClockStatus* FreqCheck);
extern ErrorStatus PCF8563SetOutClk(PCF8563_FreqOut FreqSet);
extern ErrorStatus PCF8563OffOutClk(void);

void PCF8563_Testfunct(void);


#endif /* PCF8563_PCF8563_H_ */
