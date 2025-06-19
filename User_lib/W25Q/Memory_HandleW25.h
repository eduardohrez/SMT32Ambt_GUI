/*
 * Memory_HandleW25.h
 *
 *  Created on: Mar 8, 2025
 *      Author: eduar
 */

#ifndef W25Q_MEMORY_HANDLEW25_H_
#define W25Q_MEMORY_HANDLEW25_H_

#include "main.h"

#define MemHandMaxWriteBytes		((uint8_t)0xFF)


typedef enum StatusProcess
{
	ProcessSucees = 0,
	ProcessInwork,
	ProcessError
} StatProcess;

/*Erase*/
typedef enum EraseMem
{
	Erase4kb = 0,
	Erase32kb,
	Erase64kb,
	EraseAll
} MemHandEraseSize;

#define MemHandle_F_R1_BUSSY 		((uint8_t)0x01)
#define MemHandle_F_R1_WRITE_ENB	((uint8_t)0x02)
#define MemHandle_F_R1_BLOCK_PRTC	((uint8_t)0x1C)
#define MemHandle_F_R1_TB_PRTC		((uint8_t)0x20)
#define MemHandle_F_R1_SEC_PRTC_B	((uint8_t)0x40)
#define MemHandle_F_R1_SEC_RG_P0	((uint8_t)0x80)


extern StatProcess MemHandleInit(void);
extern StatProcess MemHandleWrite(uint8_t *data, uint32_t Size, uint32_t AddresStart);
extern StatProcess MemHandleRead(uint8_t *data, uint32_t Size, uint32_t AddresStart);
extern StatProcess MemHandleEraseByaddrs(uint32_t AddresStart,MemHandEraseSize SizeErase);
extern StatProcess MemHandleGetStatusRegR1(uint8_t *Register1);
extern StatProcess MemHandleGetStatusRegR2(void);
extern StatProcess MemHandleGetStatusRegR3(void);
/*Todo only to test*/
void MemHandleTest(void);

#endif /* W25Q_MEMORY_HANDLEW25_H_ */
