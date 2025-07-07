/*
 * Sync_uart.h
 *
 *  Created on: Jul 5, 2025
 *      Author: eduar
 */

#ifndef SYNC_TIME_SYNC_UART_H_
#define SYNC_TIME_SYNC_UART_H_

#include "main.h"


extern void Sync_uart_Init(void);
extern void Sync_uart_Run(void);
extern void Sync_uart_Callback(uint8_t *buffer,uint32_t Len);
#endif /* SYNC_TIME_SYNC_UART_H_ */
