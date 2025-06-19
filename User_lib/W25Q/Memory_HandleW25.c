/*
 * Memory_HandleW25.c
 *
 *  Created on: Mar 8, 2025
 *      Author: eduar
 */

#include "Memory_HandleW25.h"
#include "W25Q.h"

/*Define variables*/
uint8_t MemHandleBuffer[255];
uint8_t MemHandleCurrentAddr;
uint8_t MemHandleStatusR1;
/*Define functions*/
static void MemHandleInitVarb(void);


StatProcess MemHandleInit(void)
{
	volatile uint8_t JdecId[5];
	MemHandleInitVarb();
	StatProcess Status = ProcessError;
	init_W25Q();
	if(W25Q_JEDEC_ID(JdecId) == SUCCESS)
	{
		Status = ProcessSucees;
	}
	return Status;
}

static void MemHandleInitVarb(void)
{
	uint16_t index;
	for (index = 0; index < GLB_Usr_Array_Size_uint32(MemHandleBuffer); index++)
	{
		MemHandleBuffer[index] = PRJ_u8_ZERO;
	}
}


void MemHandleTest(void)
{
	//MemHandleRead(MemHandleBuffer,255,0x00);
}

StatProcess MemHandleGetStatusRegR1(uint8_t *Register1)
{
	StatProcess Status = ProcessError;

	if( W25Q_Read_Status_Register_1(MemHandleStatusR1) ==  SUCCESS)
	{
		*Register1 = MemHandleStatusR1;
		Status = ProcessSucees;
	}
	return 	Status;
}


StatProcess MemHandleRead(uint8_t *data, uint32_t Size, uint32_t AddresStart)
{
	StatProcess Status = ProcessError;
	if(W25Q_Read_Data(AddresStart,data,Size) == SUCCESS)
	{
		Status = ProcessSucees;
	}
	return Status;
}

StatProcess MemHandleWrite(uint8_t *data, uint32_t Size, uint32_t AddresStart)
{
	StatProcess Status = ProcessError;
	if(W25Q_Write_Enable() == SUCCESS)
	{
		if(W25Q_Page_Program(AddresStart,data,Size) == SUCCESS)
		{
			W25Q_Write_Disable();
			Status = ProcessSucees;
		}
	}
	return Status;
}

/*Erase at least 4kb, 32kb,64kb, all */
StatProcess MemHandleEraseByaddrs(uint32_t AddresStart,MemHandEraseSize SizeErase)
{
	StatProcess Status = ProcessError;

	switch (SizeErase)
	{
		case Erase4kb:

			if (W25Q_Sector_Erase_4KB(AddresStart) == SUCCESS)
			{
				Status = ProcessSucees;
			}

			break;
		case Erase32kb:

			if (W25Q_Block_Erase_32KB(AddresStart) == SUCCESS)
			{
				Status = ProcessSucees;
			}

			break;
		case Erase64kb:

			if (W25Q_Block_Erase_64KB(AddresStart) == SUCCESS)
			{
				Status = ProcessSucees;
			}

			break;
		case EraseAll:

			if ( W25Q_Chip_Erase() == SUCCESS )
			{
				Status = ProcessSucees;
			}

			break;

		default:
			/*No exist the command*/
			break;
	}
	return Status;
}


