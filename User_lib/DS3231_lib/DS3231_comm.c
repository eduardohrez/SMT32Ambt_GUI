/*
 * DS3231_comm.c
 *
 *  Created on: Mar 16, 2025
 *      Author: eduar
 */

#include "main.h"
#include "DS3231_comm.h"
#include "i2c_base.h"

#define DS3231_Seconds  ((uint8_t)0)
#define DS3231_Minutes  ((uint8_t)1)
#define DS3231_Hours  	((uint8_t)2)
#define DS3231_Day  	((uint8_t)3)
#define DS3231_Date  	((uint8_t)4)
#define DS3231_Month_Century  	((uint8_t)5)
#define DS3231_Year  			((uint8_t)6)
#define DS3231_Alarm1Seconds  	((uint8_t)7)
#define DS3231_Alarm1Minutes  	((uint8_t)8)
#define DS3231_Alarm1Hours  	((uint8_t)9)
#define DS3231_Alarm1DayAlarm1Date  ((uint8_t)10)
#define DS3231_Alarm2Minutes  		((uint8_t)11)
#define DS3231_Alarm2Hours  		((uint8_t)12)
#define DS3231_Alarm2DateAlarm2DayDate  ((uint8_t)13)
#define DS3231_Control  		((uint8_t)14)
#define DS3231_Control_Status  	((uint8_t)15)
#define DS3231_AgingOffset  	((uint8_t)16)
#define DS3231_MSBofTemp  		((uint8_t)17)
#define DS3231_LSBofTemp  		((uint8_t)18)

/*Tables*/
const uint8_t CommandsDS3231[] =
{
0x00,  /*FUNCTION Seconds*/
0x01,  /*FUNCTION Minutes*/
0x02,  /*FUNCTION Hours*/
0x03,  /*FUNCTION Day*/
0x04,  /*FUNCTION Date*/
0x05,  /*FUNCTION Month/ Century*/
0x06,  /*FUNCTION Year*/
0x07,  /*FUNCTION Alarm 1 Seconds*/
0x08,  /*FUNCTION Alarm 1 Minutes*/
0x09,  /*FUNCTION Alarm 1 Hours*/
0x0A,  /*FUNCTION Alarm 1 Day Alarm 1 Date*/
0x0B,  /*FUNCTION Alarm 2 Minutes*/
0x0C,  /*FUNCTION Alarm 2 Hours*/
0x0D,  /*FUNCTION Alarm 2 Date  Alarm 2 Day Date*/
0x0E,  /*FUNCTION Control*/
0x0F,  /*FUNCTION Control/Status*/
0x10,  /*FUNCTION Aging Offset*/
0x11,  /*FUNCTION MSB of Temp*/
0x12   /*FUNCTION LSB of Temp*/
};


/*Declare functions static*/

static ErrorStatus DS3231_ControlConf(bool DefaultCRT,uint8_t SetControl);
static ErrorStatus DS3231_Getseconds(uint8_t *Seconds);
static ErrorStatus DS3231_GetMinutes(uint8_t *Minutes);
static ErrorStatus DS3231_GetHours(uint8_t *Hours);
static ErrorStatus DS3231_GetDay(uint8_t *Day);
static ErrorStatus DS3231_GetDate(uint8_t *Date);
static ErrorStatus DS3231_GetMonth(uint8_t *Month);
static ErrorStatus DS3231_GetYear(uint8_t *Year);
static ErrorStatus DS3231_MultDataRead(uint8_t* Buffer,uint8_t StarCMD ,uint8_t NumData);
static ErrorStatus DS3231_MultDataWrite(uint8_t* Buffer,uint8_t StarCMD ,uint8_t NumData);

static ErrorStatus DS3231_SetHour_HMS(uint8_t Hours,uint8_t Minutes,uint8_t Seconds);

/*Declare variables*/
static DS3231_StrDateHour DS3231_Time;

/*Implement functions */
extern void DS3231_Test(void)
{
	uint8_t VarbTest;
	volatile uint8_t buffdesp[8];
	//DS3231_ControlConf(1,0);
	//DS3231_GetYear(buffdesp );
//	DS3231_GetMonth(&buffdesp[1] );
//	DS3231_GetDate(&buffdesp[2] );
//	//DS3231_GetDay(&buffdesp[3] );
//	DS3231_GetHours(&buffdesp[4] );
//	DS3231_GetMinutes(&buffdesp[5] );
	//DS3231_Getseconds(buffdesp );
	DS3231_MultDataRead(buffdesp,DS3231_Seconds,(DS3231_Year-DS3231_Seconds));
}

static ErrorStatus DS3231_ControlConf(bool DefaultCRT,uint8_t SetControl)
{
	uint8_t bufferSend[2] = {DS3231_Control,PRJ_u8_ZERO};
	uint8_t ConfigControl = PRJ_u8_ZERO;
	uint8_t ReadData = PRJ_u8_ZERO;
	ErrorStatus StatusRead;
	if(DefaultCRT)
	{
		ConfigControl |= EOSC_cm_he;
		ConfigControl |= BBSQW_cm_he;
		bufferSend[1] = ConfigControl;
		StatusRead = I2C_BaseWrite(DS3231_Address, bufferSend, GLB_Usr_Array_Size_uint8(bufferSend));
		if(StatusRead == SUCCESS)
		{
			ReadData = DS3231_Control;
			StatusRead = I2C_BaseWrite(DS3231_Address, &ReadData, DS3231_SizeCMD);
			ReadData = PRJ_u8_ZERO;
			StatusRead = I2C_BaseRead(DS3231_Address,&ReadData,DS3231_SizeCMD);
		}
	}
	else
	{

	}
	return StatusRead;
}

void DS3231_SetSyncTime(Sync_uart_TimeStruct TimeSync)
{
	uint8_t BufferSetData[(DS3231_Year-DS3231_Seconds) + PRJ_u8_ONE];
	/*Convert to send to DS3231*/
	BufferSetData[DS3231_Seconds] = ((TimeSync.Seconds / 10) << 4) | ((TimeSync.Seconds % 10) & 0x0F);
	BufferSetData[DS3231_Minutes] = ((TimeSync.Minutes / 10) << 4) | ((TimeSync.Minutes % 10) & 0x0F);
	BufferSetData[DS3231_Day] = TimeSync.WeekDay;
	BufferSetData[DS3231_Date] = ((TimeSync.Days / 10) << 4) | ((TimeSync.Days % 10) & 0x0F);
	BufferSetData[DS3231_Month_Century] =  ((TimeSync.Days / 10) << 4) | ((TimeSync.Month % 10) & 0x0F);
	//BufferSetData[DS3231_Month_Century] |=
	BufferSetData[DS3231_Year] = ((TimeSync.Years / 10) << 4) | ((TimeSync.Years % 10) & 0x0F);
	/*Set Hour is on 24 hours format*/
	BufferSetData[DS3231_Hours] = (TimeSync.Hour % 10) & 0x0F ;
	if(TimeSync.Hour > 9)
	{
		BufferSetData[DS3231_Hours] |= (PRJ_u8_ONE << (3 + (TimeSync.Hour / 10)));
	}


	DS3231_MultDataWrite(BufferSetData,DS3231_Seconds,(DS3231_Year-DS3231_Seconds)+ PRJ_u8_ONE);
}

DS3231_StrDateHour DS3231_GetHour(void)
{
	DS3231_StrDateHour TimeRetun;
	uint8_t BuffData[(DS3231_Year-DS3231_Seconds)+PRJ_u8_ONE];

	if(DS3231_MultDataRead(BuffData,DS3231_Seconds,(DS3231_Year-DS3231_Seconds) + PRJ_u8_ONE) == SUCCESS)
	{
		TimeRetun.Seconds = (((BuffData[DS3231_Seconds] & 0xF0) >> 4) * 10) + (BuffData[DS3231_Seconds] & 0x0F);
		TimeRetun.Minutes = ((BuffData[DS3231_Minutes] >> 4) *10) + (BuffData[DS3231_Minutes] & 0x0F);
		TimeRetun.Day =  (BuffData[DS3231_Day] & 0x07);
		TimeRetun.Date = ((BuffData[DS3231_Date] >> 4) *10) + (BuffData[DS3231_Date] & 0x0F);
		TimeRetun.Month = (((BuffData[DS3231_Month_Century] & 0x10)>> 4) *10) + (BuffData[DS3231_Month_Century] & 0x0F);
		TimeRetun.Year = ((BuffData[DS3231_Year] >> 4) *10) + (BuffData[DS3231_Year] & 0x0F);
		/*Check Hour*/
		if((BuffData[DS3231_Hours] & 0x80) != PRJ_u8_ZERO)
		{
			/*is 12 hours enable pm/am*/
			TimeRetun.Hour = (((BuffData[DS3231_Hours] & 0x10)>> 4) *10) + (BuffData[DS3231_Hours] & 0x0F);
		}
		else
		{
			TimeRetun.Hour = (((BuffData[DS3231_Hours] & 0x20)>> 5) *20) + (((BuffData[DS3231_Hours] & 0x10)>> 4) *10) + (BuffData[DS3231_Hours] & 0x0F);
		}
		DS3231_Time = TimeRetun;
	}
	return TimeRetun;
}

DS3231_StrDateHour DS3231_ReadByStoreTime(void)
{
	return DS3231_Time;
}

uint32_t DS3231_ReadTimeSigleValue(bool GetFormat24h)
{
	uint32_t HourRet = PRJ_u8_ZERO;

	HourRet = DS3231_Time.Seconds;
	HourRet +=  DS3231_Time.Minutes*100;

	if(GetFormat24h || (DS3231_Time.Hour <= 12) )
	{
		HourRet +=  DS3231_Time.Hour*10000;
	}
	else
	{
		HourRet +=  (DS3231_Time.Hour-12)*10000;
	}
	return HourRet;
}

static ErrorStatus DS3231_MultDataRead(uint8_t* Buffer,uint8_t StarCMD ,uint8_t NumData)
{
	uint8_t SizeCmd = GLB_Usr_Array_Size_uint8(CommandsDS3231);
	ErrorStatus StatusReport = ERROR;
	if((StarCMD <= SizeCmd) && ((StarCMD + NumData) <= SizeCmd))
	{
		StarCMD = CommandsDS3231[StarCMD];
		if(I2C_BaseWrite(DS3231_Address, &StarCMD, DS3231_SizeCMD) == SUCCESS )
		{
			StatusReport = I2C_BaseRead(DS3231_Address,Buffer,NumData);
		}

	}
	return StatusReport;
}

static ErrorStatus DS3231_MultDataWrite(uint8_t* Buffer,uint8_t StarCMD ,uint8_t NumData)
{
	uint8_t SizeCmd = GLB_Usr_Array_Size_uint8(CommandsDS3231);
	uint8_t BufferData[NumData + PRJ_u8_ONE];
	uint8_t Index;
	ErrorStatus StatusReport = ERROR;

	for (Index = PRJ_u8_ONE; Index < (NumData + PRJ_u8_ONE); Index++)
	{
		BufferData[Index ] = *(Buffer + (Index -1));
	}

	if((StarCMD <= SizeCmd) && ((StarCMD + NumData) <= SizeCmd))
	{
		BufferData[PRJ_u8_ZERO] =  CommandsDS3231[StarCMD];
		NumData++;
		StatusReport =  I2C_BaseWrite(DS3231_Address, BufferData, NumData);
	}
	return StatusReport;
}

static ErrorStatus DS3231_Getseconds(uint8_t *Seconds)
{
	uint8_t GetSeconds = PRJ_u8_ZERO;
	uint8_t SetComand = DS3231_Seconds;
	ErrorStatus StatusRead ;
	StatusRead = I2C_BaseWrite(DS3231_Address, &SetComand, DS3231_SizeCMD);
	StatusRead = I2C_BaseRead(DS3231_Address,&GetSeconds,DS3231_SizeCMD);
	GetSeconds = ((_10Seconds_cm_h0 & GetSeconds)>>4)*10 + (Seconds_cm_h0&GetSeconds);
	*Seconds = GetSeconds;
	return StatusRead;
}


static ErrorStatus DS3231_GetMinutes(uint8_t *Minutes)
{
	uint8_t GetMinutes = PRJ_u8_ZERO;
	uint8_t SetComand = DS3231_Minutes;
	ErrorStatus StatusRead;
	StatusRead = I2C_BaseWrite(DS3231_Address, &SetComand, DS3231_SizeCMD);
	StatusRead = I2C_BaseRead(DS3231_Address,&GetMinutes,DS3231_SizeCMD);
	*Minutes = ((GetMinutes & _10Minutes_cm_h1)>>4)*10 + (GetMinutes&Minutes_cm_h1);
	return StatusRead;
}

static ErrorStatus DS3231_GetHours(uint8_t *Hour)
{
	uint8_t GetHour = PRJ_u8_ZERO;
	uint8_t SetComand = DS3231_Hours;
	ErrorStatus StatusRead;
	StatusRead = I2C_BaseWrite(DS3231_Address, &SetComand, DS3231_SizeCMD);
	StatusRead = I2C_BaseRead(DS3231_Address,&GetHour,DS3231_SizeCMD);
	*Hour = ((GetHour & _10Hour_cm_h2)>>4)*10 + (GetHour&Hour_cm_h2);
	return StatusRead;
}

static ErrorStatus DS3231_GetDay(uint8_t *Day)
{
	uint8_t GetDay = PRJ_u8_ZERO;
	uint8_t SetComand = DS3231_Day;
	ErrorStatus StatusRead;
	StatusRead = I2C_BaseWrite(DS3231_Address, &SetComand, DS3231_SizeCMD);
	StatusRead = I2C_BaseRead(DS3231_Address,&GetDay,DS3231_SizeCMD);
	*Day =  (GetDay&Day_cm_h3);
	return StatusRead;
}

static ErrorStatus DS3231_GetDate(uint8_t *Date)
{
	uint8_t GetDate = PRJ_u8_ZERO;
	uint8_t SetComand = DS3231_Date;
	ErrorStatus StatusRead;
	StatusRead = I2C_BaseWrite(DS3231_Address, &SetComand, DS3231_SizeCMD);
	StatusRead = I2C_BaseRead(DS3231_Address,&GetDate,DS3231_SizeCMD);
	*Date =  ((GetDate & _10Date_cm_h4)>>4)*10 + (GetDate&Date_cm_h4);
	return StatusRead;
}

static ErrorStatus DS3231_GetMonth(uint8_t *Month)
{
	uint8_t GetMonth = PRJ_u8_ZERO;
	uint8_t SetComand = DS3231_Month_Century;
	ErrorStatus StatusRead;
	StatusRead = I2C_BaseWrite(DS3231_Address, &SetComand, DS3231_SizeCMD);
	StatusRead = I2C_BaseRead(DS3231_Address,&GetMonth,DS3231_SizeCMD);
	*Month =  ((GetMonth & _10Month_cm_h5)>>4)*10 + (GetMonth&Month_cm_h5);
	return StatusRead;
}

static ErrorStatus DS3231_GetYear(uint8_t *Year)
{
	uint8_t GetYear = PRJ_u8_ZERO;
	uint8_t SetComand = DS3231_Year;
	ErrorStatus StatusRead;
	StatusRead = I2C_BaseWrite(DS3231_Address, &SetComand, DS3231_SizeCMD);
	StatusRead = I2C_BaseRead(DS3231_Address,&GetYear,DS3231_SizeCMD);
	*Year =  ((GetYear & _10Year_cm_h6)>>4)*10 + (GetYear&Year_cm_h6);
	return StatusRead;
}

/*Implement the code*/


