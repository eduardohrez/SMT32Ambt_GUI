/*
 * PCF8563.c
 *
 *  Created on: Jun 21, 2025
 *      Author: eduar
 */

#include "PCF8563.h"
#include "i2c_base.h"
#include "main.h"
#include "GLB_User_Defines.h"
/*Defines implemented*/
#define PCF8563_ADDRESS		((uint8_t)0xA2)

#define PCF8563_ControlStatus1_Mask		((uint8_t)0xFF) /*0*/
#define PCF8563_ControlStatus2_Mask		((uint8_t)0x1F) /*1*/
#define PCF8563_VLSeconds_Mask			((uint8_t)0xFF) /*2*/
#define PCF8563_Minutes_MASK			((uint8_t)0x7F) /*3*/
#define PCF8563_Hour_Mask				((uint8_t)0x3F) /*4*/
#define PCF8563_Days_Mask				((uint8_t)0x3F) /*5*/
#define PCF8563_WeekDays_Mask			((uint8_t)0x07) /*6*/
#define PCF8563_CenturyMonths_Mask		((uint8_t)0x9F) /*7*/
#define PCF8563_Years_Mask				((uint8_t)0xFF) /*8*/
#define PCF8563_MinuteAlam_Mask			((uint8_t)0xFF) /*9*/
#define PCF8563_HourAlam_Mask			((uint8_t)0xBF) /*A*/
#define PCF8563_DayAlam_Mask			((uint8_t)0xBF) /*B*/
#define PCF8563_WeekDaysAlarm_Mask		((uint8_t)0x87) /*C*/
#define PCF8563_CLKOUTControl_Mask		((uint8_t)0x83) /*D*/
#define PCF8563_TimerControl_Mask		((uint8_t)0x83) /*E*/
#define PCF8563_Timer_Mask				((uint8_t)0xFF) /*F*/

/*CMD*/
#define PCF8563_ControlStatus1_CMD		((uint8_t)0) /*0*/
#define PCF8563_ControlStatus2_CMD		((uint8_t)1) /*1*/
#define PCF8563_VLSeconds_CMD			((uint8_t)2) /*2*/
#define PCF8563_Minutes_CMD				((uint8_t)3) /*3*/
#define PCF8563_Hour_CMD				((uint8_t)4) /*4*/
#define PCF8563_Days_CMD				((uint8_t)5) /*5*/
#define PCF8563_WeekDays_CMD			((uint8_t)6) /*6*/
#define PCF8563_CenturyMonths_CMD		((uint8_t)7) /*7*/
#define PCF8563_Years_CMD				((uint8_t)8) /*8*/
#define PCF8563_MinuteAlam_CMD			((uint8_t)9) /*9*/
#define PCF8563_HourAlam_CMD			((uint8_t)10) /*A*/
#define PCF8563_DayAlam_CMD				((uint8_t)11) /*B*/
#define PCF8563_WeekDaysAlarm_CMD		((uint8_t)12) /*C*/
#define PCF8563_CLKOUTControl_CMD		((uint8_t)13) /*D*/
#define PCF8563_TimerControl_CMD		((uint8_t)14) /*E*/
#define PCF8563_Timer_CMD				((uint8_t)15) /*F*/

/*Mask Get Values*/
#define PCF8563_MaskSeconds				((uint8_t)0x7F)
#define PCF8563_MaskUSeconds			((uint8_t)0x0F) /*Unit for seconds*/
#define PCF8563_MaskTSeconds			((uint8_t)0x70) /*ten place for seconds*/
/*Minutes*/
#define PCF8563_MaskUMinutes			((uint8_t)0x0F) /*Unit for Minutes*/
#define PCF8563_MaskTMinutes			((uint8_t)0x70) /*ten place for Minutes*/


#define PCF8563_MaskMonth				((uint8_t)0x1F)
#define PCF8563_MaskCentury				((uint8_t)0x80)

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
		 PCF8563_CenturyMonths_Mask,	/*7*/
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
	ErrorStatus Status = ERROR;
	if( (CMD < GLB_Usr_Array_Size_uint8(PCF8563_CheckCommandMask)) &&
		(((~PCF8563_CheckCommandMask[CMD]) & Value) == PRJ_u8_ZERO) )
	{
		BufferSend[0] = CMD;
		BufferSend[1] = Value;
		Status = I2C_BaseWrite(PCF8563_ADDRESS,BufferSend,2);
	}
	else
	{
		/*error on CMD*/
	}
	return Status;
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
	for (Index = PRJ_u8_ZERO; Index < (sizeof(PCF8563Time)/8); Index++)
	{
		((uint8_t*)&PCF8563Time)[Index] = PRJ_u8_ZERO;
	}
}

void GetSeconds(void)
{
	PCF8563ReadComand(PCF8563_VLSeconds_CMD,&PCF8563Time.Seconds);
}

void GetMinutes(void)
{
	PCF8563ReadComand(PCF8563_Minutes_CMD,&PCF8563Time.Minutes);
}

void GetHour(void)
{
	PCF8563ReadComand(PCF8563_Hour_CMD,&PCF8563Time.Hour);
}

void GetDays(void)
{
	PCF8563ReadComand(PCF8563_Days_CMD,&PCF8563Time.Days);
}

void GetWeek(void)
{
	PCF8563ReadComand(PCF8563_WeekDays_CMD,&PCF8563Time.WeekDay);
}

void GetMonth(void)
{
	PCF8563ReadComand(PCF8563_CenturyMonths_CMD,&PCF8563Time.Month);
}

void GetCentury(void)
{
	PCF8563ReadComand(PCF8563_CenturyMonths_CMD,&PCF8563Time.Century);
}

void GetYears(void)
{
	PCF8563ReadComand(PCF8563_Years_CMD,&PCF8563Time.Years);
}

void PCF8563_Testfunct(void)
{
	uint8_t Buffer[7];
//	GetSeconds();
//	GetMinutes();
//	GetHour();
//	GetDays();
//	GetMonth();
//	GetYears();
	PCF8563ContinueRead(PCF8563_VLSeconds_CMD,Buffer,7);
}

PCF8563_StatusRead PCF8563ReadSetOutClk(OutClockStatus* FreqCheck)
{
	uint8_t BufferSent = PRJ_u8_ZERO;
	PCF8563ReadComand(PCF8563_CLKOUTControl_CMD,&BufferSent);
	FreqCheck->IsOut = BufferSent >> 7;
	if(FreqCheck->IsOut != PRJ_u8_ZERO)
	{
		FreqCheck->Freq = (BufferSent & 0x03);
	}
	else
	{
		FreqCheck->Freq = FrqOff;
	}
	PCF8563Time.StatOutClck = *FreqCheck;
	return ReadyData;
}


ErrorStatus PCF8563SetOutClk(PCF8563_FreqOut FreqSet)
{
	uint8_t DataWrite = ((PRJ_u8_ONE << 7) | (FreqSet));
	ErrorStatus StatusRet;
	StatusRet = PCF8563WriteComand( PCF8563_CLKOUTControl_CMD, DataWrite);
	return StatusRet;
}

ErrorStatus PCF8563OffOutClk(void)
{
	uint8_t DataWrite = PRJ_u8_ZERO;
	ErrorStatus StatusRet;
	StatusRet = PCF8563WriteComand( PCF8563_CLKOUTControl_CMD, DataWrite);
	return StatusRet;
}
void PCF8563_WriteTime(PCF8563TimeDefines TimeToWrite)
{
	PCF8563TimeDefines WriteTime;
	/*Process seconds*/
	WriteTime.Seconds = ( (((uint8_t)(TimeToWrite.Seconds/10)) << 4)  | (TimeToWrite.Seconds%10) );
	WriteTime.Minutes = ( (((uint8_t)(TimeToWrite.Minutes/10)) << 4) | (TimeToWrite.Minutes%10) );
	WriteTime.Hour = 	(((uint8_t)(TimeToWrite.Hour/10)) << 4) | (TimeToWrite.Hour%10);
	WriteTime.Days =  	(((uint8_t)(TimeToWrite.Days/10)) << 4) | (TimeToWrite.Days%10);
	WriteTime.WeekDay = TimeToWrite.WeekDay;
	WriteTime.Century = (((uint8_t)(TimeToWrite.Century & 0x01)) << 7) | (TimeToWrite.Month) ;
	WriteTime.Years = 	TimeToWrite.Years;

	PCF8563WriteComand(PCF8563_VLSeconds_CMD,WriteTime.Seconds);
	PCF8563WriteComand(PCF8563_Minutes_CMD,	WriteTime.Minutes);
	PCF8563WriteComand(PCF8563_Hour_CMD,	WriteTime.Hour);
	PCF8563WriteComand(PCF8563_Days_CMD,	WriteTime.Days);
	PCF8563WriteComand(PCF8563_WeekDays_CMD,WriteTime.WeekDay);
	PCF8563WriteComand(PCF8563_CenturyMonths_CMD,WriteTime.Century);
	PCF8563WriteComand(PCF8563_Years_CMD,	WriteTime.Years);

}

void PCF8563_TriggerTime(void)
{
	uint8_t Buffer[(PCF8563_Years_CMD - PCF8563_VLSeconds_CMD) +1 ]; /*Check size buffer to get from PCF8563*/
	PCF8563ContinueRead(PCF8563_VLSeconds_CMD,Buffer,GLB_Usr_Array_Size_uint8(Buffer));

	PCF8563Time.Integrity = Buffer[0] >> 7;
	PCF8563Time.Seconds = ( ( (Buffer[0] & PCF8563_MaskTSeconds) >> 4 ) *10 ) + ( (Buffer[0] & PCF8563_MaskUSeconds) ) ;
	PCF8563Time.Minutes = ( (((Buffer[1] & PCF8563_MaskTMinutes) >> 4) *10) +   (Buffer[1] & PCF8563_MaskUMinutes) );
	PCF8563Time.Hour	= (((Buffer[2] & PCF8563_MaskTMinutes) >> 4)*10) +   (Buffer[2] & PCF8563_MaskUMinutes) ;
	PCF8563Time.Days	= (((Buffer[3] & PCF8563_MaskTMinutes) >> 4)*10) +   (Buffer[3] & PCF8563_MaskUMinutes);
	PCF8563Time.WeekDay = (Buffer[4] & PCF8563_WeekDays_Mask);
	PCF8563Time.Month	= (Buffer[5] & PCF8563_MaskMonth);
	PCF8563Time.Century = (Buffer[5] & PCF8563_MaskCentury);
	PCF8563Time.Years   = (Buffer[6] & PCF8563_Years_Mask);

}
