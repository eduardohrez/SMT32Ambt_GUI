/*
 * PCF8563.c
 *
 *  Created on: Jun 21, 2025
 *      Author: eduar
 */

#include "PCF8563.h"
#include "i2c_base.h"
#include "main.h"
/*Defines implemented*/
#define PCF8563_ADDRESS		((uint8_t)0xA2)

#define PCF8563_ControlStatus1_Mask		((uint8_t)0xFF) /*0*/
#define PCF8563_ControlStatus2_Mask		((uint8_t)0x1F) /*1*/
#define PCF8563_VLSeconds_Mask			((uint8_t)0xFF) /*2*/
#define PCF8563_Minutes_MASK			((uint8_t)0x7F) /*3*/
#define PCF8563_Hour_Mask				((uint8_t)0x3F) /*4*/
#define PCF8563_Days_Mask				((uint8_t)0x3F) /*5*/
#define PCF8563_WeekDays_Mask			((uint8_t)0x07) /*6*/
#define PCF8563_Century_Mask			((uint8_t)0x9F) /*7*/
#define PCF8563_Years_Mask				((uint8_t)0xFF) /*8*/
#define PCF8563_MinuteAlam_Mask			((uint8_t)0xFF) /*9*/
#define PCF8563_HourAlam_Mask			((uint8_t)0xBF) /*A*/
#define PCF8563_DayAlam_Mask			((uint8_t)0xBF) /*B*/
#define PCF8563_WeekDaysAlarm_Mask		((uint8_t)0x87) /*C*/
#define PCF8563_CLKOUTControl_Mask		((uint8_t)0x81) /*D*/
#define PCF8563_TimerControl_Mask		((uint8_t)0x81) /*E*/
#define PCF8563_Timer_Mask				((uint8_t)0xFF) /*F*/

/*implement structures*/



/*Implement Const Variables */

const uint8_t PCF8563_CheckCommandMask[] =
{
		 PCF8563_ControlStatus1_Mask,	/*0*/
		 PCF8563_ControlStatus2_Mask,	/*1*/
		 PCF8563_VLSeconds_Mask,		/*2*/
		 PCF8563_Minutes_MASK,			/*3*/
		 PCF8563_Hour_Mask,				/*4*/
		 PCF8563_Days_Mask,				/*5*/
		 PCF8563_WeekDays_Mask,			/*6*/
		 PCF8563_Century_Mask,			/*7*/
		 PCF8563_Years_Mask,			/*8*/
		 PCF8563_MinuteAlam_Mask,		/*9*/
		 PCF8563_HourAlam_Mask,			/*A*/
		 PCF8563_DayAlam_Mask,			/*B*/
		 PCF8563_WeekDaysAlarm_Mask,	/*C*/
		 PCF8563_CLKOUTControl_Mask,	/*D*/
		 PCF8563_TimerControl_Mask,		/*E*/
		 PCF8563_Timer_Mask				/*F*/
};


/*Declare Variables*/
PCF8563TimeDefines PCF8563Time;

/*Declare functions */

ErrorStatus PCF8563ReadComand(uint8_t CMD, uint8_t* Value);
ErrorStatus PCF8563WriteComand(uint8_t CMD, uint8_t Value);

void GetSeconds(void);
void GetMinutes(void);
void GetHour(void);
void GetDays(void);
void GetWeek(void);
void GetMonth(void);
void GetCentury(void);
void GetYears(void);

/*Implement Functions*/
ErrorStatus PCF8563WriteComand(uint8_t CMD, uint8_t Value)
{
	uint8_t BufferSend[2];
	if( (CMD < GLB_Usr_Array_Size_uint8(PCF8563_CheckCommandMask)) &&
		(((~PCF8563_CheckCommandMask[CMD]) & Value) == PRJ_u8_ZERO) )
	{
		BufferSend[0] = CMD;
		BufferSend[1] = Value;
		I2C_BaseWrite(PCF8563_ADDRESS,BufferSend,2);
	}
	else
	{
		/*error on CMD*/
	}

}



ErrorStatus PCF8563ReadComand(uint8_t CMD, uint8_t *Value)
{
	ErrorStatus ChecksendMessage = ERROR;
	uint8_t BufferRead[2];
	if( CMD < GLB_Usr_Array_Size_uint8(PCF8563_CheckCommandMask))
	{
		BufferRead[0] = CMD;
		if(I2C_BaseWrite(PCF8563_ADDRESS,BufferRead,1) != ERROR )
		{
			BufferRead[0] = PRJ_u8_ZERO;
			ChecksendMessage = I2C_BaseRead(PCF8563_ADDRESS, BufferRead, 1);
			*Value = BufferRead[0];
		}

	}
	return ChecksendMessage;
}


ErrorStatus PCF8563ContinueRead(uint8_t InitialCMD, uint8_t *BufferRead, uint8_t Times)
{
	ErrorStatus ChecksendMessage = ERROR;
	uint8_t BufferCopy[GLB_Usr_Array_Size_uint8(PCF8563_CheckCommandMask)];
	bool CMDLessThanMaxCMD = (InitialCMD + Times) < GLB_Usr_Array_Size_uint8(PCF8563_CheckCommandMask);
	if( InitialCMD < GLB_Usr_Array_Size_uint8(PCF8563_CheckCommandMask) && CMDLessThanMaxCMD)
		{
			BufferCopy[0] = InitialCMD;
			if(I2C_BaseWrite(PCF8563_ADDRESS,BufferCopy,1) != ERROR )
			{

				ChecksendMessage = I2C_BaseRead(PCF8563_ADDRESS, BufferRead, Times);
			}

		}
	return ChecksendMessage;
}


void PCF8563_Init(void)
{
	uint16_t Index;
	for (Index = PRJ_u8_ZERO; Index < (sizeof(PCF8563Time)/8); ++Index)
	{
		((uint8_t*)&PCF8563Time)[Index] = PRJ_u8_ZERO;
	}
}

void GetSeconds(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.Seconds);
}

void GetMinutes(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.Minutes);
}

void GetHour(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.Hour);
}

void GetDays(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.Days);
}

void GetWeek(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.WeekDay);
}

void GetMonth(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.Month);
}

void GetCentury(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.Century);
}

void GetYears(void)
{
	PCF8563ReadComand(PCF8563_CheckCommandMask[PCF8563_VLSeconds_Mask],&PCF8563Time.Years);
}

void PCF8563_Testfunct(void)
{
	GetSeconds();
	GetMinutes();
	GetHour();
	GetDays();
	GetMonth();
	GetYears();
}
