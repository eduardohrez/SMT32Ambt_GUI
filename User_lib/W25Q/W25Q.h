/*
 * W25Q.h
 *
 *  Created on: Dec 27, 2023
 *      Author: eduar
 */

#ifndef W25Q_W25Q_H_
#define W25Q_W25Q_H_

#include "main.h"

/*Export Defines*/
#define	Write_Enable	            ((uint8_t)0)
#define	Volatile_SR_Write_Enable	((uint8_t)1)
#define	Write_Disable	            ((uint8_t)2)
#define	Release_Power_down_ID	    ((uint8_t)3)
#define	Manufacturer_Device_ID	    ((uint8_t)4)
#define	JEDEC_ID	                ((uint8_t)5)
#define	Read_Unique_ID	            ((uint8_t)6)
#define	Read_Data	                ((uint8_t)7)
#define	Fast_Read	                ((uint8_t)8)
#define	Page_Program	            ((uint8_t)9)
#define	Sector_Erase__4KB	        ((uint8_t)10)
#define	Block_Erase__32KB	        ((uint8_t)11)
#define	Block_Erase__64KB	        ((uint8_t)12)
#define	Chip_Erase	                ((uint8_t)13)
#define	Read_Status_Register_1	    ((uint8_t)14)
#define	Write_Status_Register_1		((uint8_t)15)
#define	Read_Status_Register_2	    ((uint8_t)16)
#define	Write_Status_Register_2	    ((uint8_t)17)
#define	Read_Status_Register_3	    ((uint8_t)18)
#define	Write_Status_Register_3	    ((uint8_t)19)
#define	Read_SFDP_Register	        ((uint8_t)20)
#define	Erase_Security_Register		((uint8_t)21)
#define	Program_Security_Register	((uint8_t)22)
#define	Read_Security_Register		((uint8_t)23)
#define	Global_Block_Lock	        ((uint8_t)24)
#define	Global_Block_Unlock	        ((uint8_t)25)
#define	Read_Block_Lock	            ((uint8_t)26)
#define	Individual_Block_Lock	    ((uint8_t)27)
#define	Individual_Block_Unlock	    ((uint8_t)28)
#define	Erase_Program_Suspend	    ((uint8_t)29)
#define	Erase_Program_Resume	    ((uint8_t)30)
#define	Power_down	                ((uint8_t)31)
#define	Enable_Reset	            ((uint8_t)32)
#define	Reset_Device	            ((uint8_t)33)


typedef struct Command_W25
{
	uint8_t commmand;
	uint8_t length_in;
	uint8_t len_dummy;
	uint8_t length_out;
	uint8_t Read_Write;

}Command_W25_s;

typedef struct Status_W25Q
{
	uint8_t status;
}Status_W25Q_s;
/*-------------------------------Functions-------------------------------*/
/*Init the device W25Q*/
extern void init_W25Q(void);

extern uint8_t W25Q_Verify(void);

extern uint8_t W25Q_Get_Status(void);


extern void Test_W25Q(void);

/*-------------------------------Functions to handle the W25Q-------------------------------*/
extern	uint8_t	W25Q_Write_Enable(void);
extern	uint8_t	W25Q_Volatile_SR_Write_Enable(void);
extern	uint8_t	W25Q_Write_Disable(void);
extern	uint8_t	W25Q_Release_Power_down_ID(uint8_t *ID);
extern	uint8_t	W25Q_Manufacturer_Device_ID(uint8_t* ID);
extern	uint8_t	W25Q_JEDEC_ID(uint8_t* Jedec_ID);
extern	uint8_t	W25Q_Read_Unique_ID(uint8_t* UID, uint8_t size);
extern	uint8_t	W25Q_Read_Data(uint32_t Address, uint8_t* Buffer,uint16_t size );
extern	uint8_t	W25Q_Fast_Read(uint32_t Address, uint8_t* Buffer,uint16_t size );
extern	uint8_t	W25Q_Page_Program(uint32_t Address, uint8_t* Buffer_in,uint16_t size );
extern	uint8_t	W25Q_Sector_Erase_4KB(uint32_t Address);
extern	uint8_t	W25Q_Block_Erase_32KB(uint32_t Address);
extern	uint8_t	W25Q_Block_Erase_64KB(uint32_t Address);
extern	uint8_t	W25Q_Chip_Erase(void);
extern	uint8_t	W25Q_Read_Status_Register_1(uint8_t* Status);
extern	uint8_t	W25Q_Write_Status_Register_1(uint8_t Status);
extern	uint8_t	W25Q_Read_Status_Register_2(uint8_t* Status);
extern	uint8_t	W25Q_Write_Status_Register_2(uint8_t Status);
extern	uint8_t	W25Q_Read_Status_Register_3(uint8_t* Status);
extern	uint8_t	W25Q_Write_Status_Register_3(uint8_t Status);
extern	uint8_t	W25Q_Read_SFDP_Register(uint8_t Address, uint8_t* Buffer );
extern	uint8_t	W25Q_Erase_Security_Register_5(uint32_t Address);
extern	uint8_t	W25Q_Program_Security_Register_5(uint32_t Address, const uint8_t Buffer[],uint16_t size );
extern	uint8_t	W25Q_Read_Security_Register_5(uint8_t Address, uint8_t* Buffer );
extern	uint8_t	W25Q_Global_Block_Lock(void);
extern	uint8_t	W25Q_Global_Block_Unlock(void);
extern	uint8_t	W25Q_Read_Block_Lock(uint32_t Address, uint8_t* Buffer );
extern	uint8_t	W25Q_Individual_Block_Lock(uint32_t Addrses);
extern	uint8_t	W25Q_Individual_Block_Unlock(uint32_t Address);
extern	uint8_t	W25Q_Erase_Program_Suspend(void);
extern	uint8_t	W25Q_Erase_Program_Resume(void);
extern	uint8_t	W25Q_Power_down(void);
extern	uint8_t	W25Q_Enable_Reset(void);
extern	uint8_t	W25Q_Reset_Device(void);


#endif /* W25Q_W25Q_H_ */
