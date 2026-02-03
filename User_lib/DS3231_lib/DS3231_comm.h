/*
 * DS3231_comm.h
 *
 *  Created on: Mar 16, 2025
 *      Author: eduar
 */

#ifndef DS3231_LIB_DS3231_COMM_H_
#define DS3231_LIB_DS3231_COMM_H_

#include "main.h"
#include "Sync_uart.h"
/*Address DS3231*/
#define DS3231_Address	((uint8_t)0xd0)
#define DS3231_SizeCMD	((uint8_t)1)
/*Defines for commands mask*/
/*FUNCTION Seconds*/
#define _10Seconds_cm_h0 0x70
#define Seconds_cm_h0 0xf

/*FUNCTION Minutes*/
#define _10Minutes_cm_h1 0x70
#define Minutes_cm_h1 0xf

/*FUNCTION Hours*/
#define _12_24_cm_h2 0x40
#define AM_PM20Hour_cm_h2 0x20
#define _10Hour_cm_h2 0x10
#define Hour_cm_h2 0xf

/*FUNCTION Day*/
#define Day_cm_h3 0x7

/*FUNCTION Date*/
#define _10Date_cm_h4 0x30
#define Date_cm_h4 0xf

/*FUNCTION Month/ Century*/
#define _10Month_cm_h5 0x10
#define Month_cm_h5 0xf

/*FUNCTION Year*/
#define _10Year_cm_h6 0xf0
#define Year_cm_h6 0xf

/*FUNCTION Alarm 1 Seconds*/
#define A1M1_cm_h7 0x80
#define _10Seconds_cm_h7 0x70
#define Seconds_cm_h7 0xf

/*FUNCTION Alarm 1 Minutes*/
#define A1M2_cm_h8 0x80
#define _10Minutes_cm_h8 0x70
#define Minutes_cm_h8 0xf

/*FUNCTION Alarm 1 Hours*/
#define A1M3_cm_h9 0x80
#define _12_24_cm_h9 0x40
#define AM_PM20Hour_cm_h9 0x20
#define _10Hour_cm_h9 0x10
#define Hour_cm_h9 0xf

/*FUNCTION Alarm 1 Day Alarm 1 Date*/
#define A1M4_cm_ha 0x80
#define DY_DT_cm_ha 0x40
#define _10Date_cm_ha 0x20
#define Day_cm_ha 0x10
#define Alarm1_cm_ha 0xf

/*FUNCTION Alarm 2 Minutes*/
#define A2M2_cm_hb 0x80
#define _10Minutes_cm_hb 0x70
#define Minutes_cm_hb 0xf

/*FUNCTION Alarm 2 Hours*/
#define A2M3_cm_hc 0x80
#define _12_24_cm_hc 0x40
#define AM_PM20Hour_cm_hc 0x20
#define _10Hour_cm_hc 0x10
#define Hour_cm_hc 0xf

/*FUNCTION Alarm 2 Date  Alarm 2 Day Date*/
#define A2M4_cm_hd 0x80
#define DY_DT_cm_hd 0x40
#define _10Date_cm_hd 0x30
#define Day_Date_cm_hd 0xf

/*FUNCTION Control*/
#define EOSC_cm_he 0x80
#define BBSQW_cm_he 0x40
#define CONV_cm_he 0x20
#define RS2_cm_he 0x10
#define RS1_cm_he 0x8
#define INTCN_cm_he 0x4
#define A2IE_cm_he 0x2
#define A1IE_cm_he 0x1

/*FUNCTION Control/Status*/
#define EN32kHz_cm_hf 0x8
#define BSY_cm_hf 0x4
#define A2F_cm_hf 0x2
#define A1F_cm_hf 0x1

/*FUNCTION Aging Offset*/
#define SIGN_cm_h10 0x80
#define DATA_cm_h10 0x7f

/*FUNCTION MSB of Temp*/
#define SIGN_cm_h11 0x80
#define DATA_cm_h11 0x7f

/*FUNCTION LSB of Temp*/
#define DATA_cm_h12 0xc0

/*Declare structure for Hour*/
typedef struct
{
	uint8_t Seconds;
	uint8_t Minutes;
	uint8_t Hour;
	uint8_t Day;
	uint8_t Date;
	uint8_t Month;
	uint8_t Year;
}DS3231_StrDateHour;

extern ErrorStatus DS3231_Init(void);
extern DS3231_StrDateHour DS3231_GetHour(void);
extern void DS3231_SetSyncTime(Sync_uart_TimeStruct TimeSync);
extern DS3231_StrDateHour DS3231_ReadByStoreTime(void);
extern uint32_t	DS3231_ReadTimeSigleValue(bool GetFormat24h);

extern void DS3231_Test(void);

#endif /* DS3231_LIB_DS3231_COMM_H_ */
