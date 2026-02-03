/*
 * Sync_uart.h
 *
 *  Created on: Jul 5, 2025
 *      Author: eduar
 */

#ifndef SYNC_TIME_SYNC_UART_H_
#define SYNC_TIME_SYNC_UART_H_

#include "main.h"

/*Struct for time data to sync to RTC*/
typedef struct
{

uint8_t Years;		/*0*/
uint8_t Century;	/*1*/
uint8_t Month;		/*2*/
uint8_t WeekDay;	/*3*/
uint8_t Days;		/*4*/
uint8_t Hour;		/*5*/
uint8_t Minutes;	/*6*/
uint8_t Seconds;	/*7*/
}Sync_uart_TimeStruct;


extern void Sync_uart_Init(void);
extern void Sync_uart_Run(void);
extern void Sync_uart_Callback(uint8_t *buffer,uint32_t Len);
#endif /* SYNC_TIME_SYNC_UART_H_ */
