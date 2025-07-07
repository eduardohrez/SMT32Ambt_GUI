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
		&Sync_uart_GetTime.Seconds,
		&Sync_uart_GetTime.Minutes,
		&Sync_uart_GetTime.Days,
		&Sync_uart_GetTime.WeekDay,
		&Sync_uart_GetTime.Month,
		&Sync_uart_GetTime.Years

};


static bool Sync_uart_ReciveData(void);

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


				IndexPattern = PRJ_u8_ZERO;
			}
			else
			{
				IndexPattern++;
			}
		}
	}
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

