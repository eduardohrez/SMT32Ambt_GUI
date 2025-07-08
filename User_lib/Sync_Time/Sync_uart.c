/*
 * Sync_uart.c
 *
 *  Created on: Jul 5, 2025
 *      Author: eduar
 */
#include "Sync_uart.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include "GLB_User_Defines.h"
#include "PCF8563.h"

/*Defines*/



/*Variables*/

PCF8563TimeDefines Sync_uart_GetTime;
bool Sync_uart_ReadyToWrite;

/*Const*/
const char Sync_uart_St_Pattern[]  = "TS";
const char Sync_uart_End_Pattern[] = ":";

/*Tables */
uint8_t* Sync_uart_TableValues[] =
{
		&Sync_uart_GetTime.Seconds,	/*0*/
		&Sync_uart_GetTime.Minutes,	/*1*/
		&Sync_uart_GetTime.Days,	/*2*/
		&Sync_uart_GetTime.WeekDay,	/*3*/
		&Sync_uart_GetTime.Month,	/*4*/
		&Sync_uart_GetTime.Years	/*5*/

};


static bool Sync_uart_ReciveData(void);
static uint8_t Sync_uart_StoreData(uint8_t *Buffer, uint8_t len);

/*Implemented functions */

extern void Sync_uart_Init(void)
{
	uint16_t index;
	Sync_uart_ReadyToWrite = PRJ_b_FALSE;
	for (index = PRJ_u8_ZERO; index < sizeof(Sync_uart_GetTime); index++)
	{
		((uint8_t*)&Sync_uart_GetTime)[index] = PRJ_u8_ZERO;
	}
}

extern void Sync_uart_Run(void)
{
	Sync_uart_ReciveData();
}

extern void Sync_uart_Callback(uint8_t *buffer,uint32_t Len)
{
	uint32_t Index;
	uint32_t IndexPattern = PRJ_u8_ZERO;

	for (Index = PRJ_u8_ZERO; Index < Len; Index++)
	{
		if(Sync_uart_St_Pattern[IndexPattern] == buffer[Index])
		{
			if(IndexPattern >= 2)
			{
				/*Check which is the value*/
				Index = Index + Sync_uart_StoreData(&buffer[Index], (Len - Index));

				IndexPattern = PRJ_u8_ZERO;
			}
			else
			{
				IndexPattern++;
			}
		}
		else
		{
			IndexPattern = PRJ_u8_ZERO;
		}
	}
}

uint8_t Sync_uart_StoreData(uint8_t *Buffer, uint8_t len)
{
	uint8_t Index;
	uint8_t TypeData = Buffer[0];	/*Buffer for extract the data*/
	uint8_t BufferDataGet[4];
	uint8_t RetIndex = PRJ_u8_ONE;
	uint32_t ValueData = PRJ_u8_ZERO;

	Buffer++;

	for (Index = PRJ_u8_ZERO; Index < len; Index++)
	{
		if(  ((char)Buffer[Index]) == ':' )
		{
			break;
		}
		else
		{
			BufferDataGet[Index] = Buffer[Index];
		}
	}
	if(len < 4)
	{
		ValueData =  (uint32_t)BufferDataGet;
		if(ValueData < PRJ_u8_ONES)
		{
			*Sync_uart_TableValues[TypeData] =  ValueData;
		}
	}
	RetIndex = RetIndex + Index;

	return RetIndex;
}

static bool Sync_uart_ReciveData(void)
{
	uint8_t *ReciveData = NULL;
	bool StatusData = PRJ_b_FALSE;
	uint16_t Len = PRJ_u8_ZERO;
	USBD_CDC_User_ExistData(&Len);
	if(Len > 20)
	{
		USBD_CDC_User_GetBufferData(ReciveData,&Len);
		if(ReciveData != NULL)
		{
			StatusData = PRJ_b_TRUE;
		}
	}

	return StatusData;
}

