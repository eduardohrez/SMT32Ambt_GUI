/*
 * W25Q.c
 *
 *  Created on: Dec 27, 2023
 *      Author: eduar
 */
#include "main.h"
#include "W25Q.h"
#include "GLB_User_Defines.h"

/*-----------------------Defines----------------------- */
#define Max_Command			Reset_Device
#define No_lengLimit 		((uint8_t)0xFF)
#define lenght_Page			((uint8_t)0xFF)
#define Max_SizeAddress 	((uint32_t)0xFFFFFF)
#define Max_lengtProcess 	((uint16_t)500)
#define Size_Address		((uint8_t)3)
#define True				((uint8_t)1)
#define False				((uint8_t)0)
#define W25Q_WriteBuf		((uint16_t)260)

/*bit filds check */
#define R1_SRP				((uint8_t)1 << 7)
#define R1_SEC				((uint8_t)1 << 6)
#define R1_TB				((uint8_t)1 << 5)
#define R1_BP2				((uint8_t)1 << 4)
#define R1_BP1				((uint8_t)1 << 3)
#define R1_BP0				((uint8_t)1 << 2)
#define R1_WEL				((uint8_t)1 << 1)
#define R1_BUSY				((uint8_t)1)
/*Define the pins for SPI*/
#define W25Q_CS_GPIO_Port	CS_FLASH_GPIO_Port
#define W25Q_CS_Pin			CS_FLASH_Pin

/*-----------------------Variables----------------------- */
SPI_HandleTypeDef *SPI_W25Q = NULL;
Status_W25Q_s W25Q_Status;

uint8_t W25Q_buffer[260]; /*Buffer for write use 02h address plus data*/
/* TODO Used to test*/
uint8_t enable_test;

/*const array*/
const Command_W25_s W25_Commands[] =
{
		/*Command, length in, length dummy, length out,Read write*/
		{0x06,	0,0,0,0},			/*1 Write_Enable*/
		{0x50,	0,0,0,0},			/*2 Volatile_SR_Write_Enable*/
		{0x04,	0,0,0,0},			/*3 Write_Disable*/
		{0xAB,	0,3,1,0},			/*4 Release_Power_down_ID*/
		{0x90,	0,3,2,0},			/*5 Manufacturer_Device_ID*/
		{0x9F,	0,0,3,0},			/*6 JEDEC_ID*/
		{0x4B,	0,4,8,0},			/*7 Read_Unique_ID*/
		{0x03,	3,0,No_lengLimit,0},/*8 Read_Data*/
		{0x0B,	3,1,No_lengLimit,0},/*9 Fast_Read*/
		{0x02,	3,0,lenght_Page ,1},/*10 Page_Program*/
		{0x20,	3,0,0,0},			/*11 Sector_Erase__4KB*/
		{0x52,	3,0,0,0},			/*12 Block_Erase__32KB*/
		{0xD8,	3,0,0,0},			/*13 Block_Erase__64KB*/
		{0xC7,	0,0,0,0},			/*14 Chip_Erase*/
		{0x05,	0,0,1,0},			/*15 Read_Status_Register_1*/
		{0x01,	1,0,0,0},			/*16 Write_Status_Register_1*/
		{0x35,	0,0,1,0},			/*17 Read_Status_Register_2*/
		{0x31,	1,0,0,0},			/*18 Write_Status_Register_2*/
		{0x15,	0,0,1,0},			/*19 Read_Status_Register_3*/
		{0x11,	1,0,0,0},			/*20 Write_Status_Register_3*/
		{0x5A,	3,1,1,0}, /*No used*/
		{0x44,	3,0,0,0},			/*21 Erase_Security_Register*/
		{0x42,	3,0,lenght_Page,0},	/*22Program_Security_Register*/
		{0x48,	3,1,1,0},			/*23 Read_Security_Register*/
		{0x7E,	0,0,0,0},			/*24 Global_Block_Lock*/
		{0x98,	0,0,0,0},			/*25 Global_Block_Unlock*/
		{0x3D,	3,0,1,0},			/*26 Read_Block_Lock*/
		{0x36,	3,0,0,0},			/*27 Individual_Block_Lock*/
		{0x39,	3,0,0,0},			/*28 Individual_Block_Unlock*/
		{0x75,	0,0,0,0},			/*29 Erase_Program_Suspend*/
		{0x7A,	0,0,0,0},			/*30 Erase_Program_Resume*/
		{0xB9,	0,0,0,0},			/*31 Power_down*/
		{0x66,	0,0,0,0},			/*32 Enable_Reset*/
		{0x99,	0,0,0,0}			/*33 Reset_Device*/
};

const uint8_t Reset_W25Q[] =
{
		0x66,
		0x99
};

/*-------------------------------Functions-------------------------------*/
/*Init storage*/
void W25Q_Init_variables	(void);
void W25Q_Init_Struct		(void);
void W25Q_Enable			(void);
void W25Q_Disable			(void);
void W25Q_Command_WithoutData(uint8_t command);
uint8_t Buffer_combined(uint32_t address,uint8_t* Buffer_data, uint8_t length_data, uint8_t buffer_out[]);

uint8_t Get_Address_32(uint32_t address,uint8_t* Buffer_address);
uint8_t W25Q_Commands_Process(uint8_t command, uint16_t length_int,uint8_t buffer_in[],uint8_t buffer_out[],uint16_t length_out);
uint8_t W25Q_Send_Commands_arr(const uint8_t* Buffer_commands,uint8_t size_buffer);

/**
  * @brief Initialize W25Q storage
  * @param None
  * @retval status
  */
void init_W25Q(void)
{
	W25Q_Init_Struct();
	W25Q_Init_variables();
	SPI_W25Q = Get_SPI_CONF();

	W25Q_Enable();

	W25Q_Send_Commands_arr(Reset_W25Q, GLB_Usr_Array_Size_uint8(Reset_W25Q) );
	W25Q_Disable();

}

/**
  * @brief Initialize structure of status of W25Q
  * @param None
  * @retval none
  */
void W25Q_Init_Struct(void)
{
	W25Q_Status.status = HAL_ERROR;
}

/**
  * @brief Initialize variables for W25Q
  * @param None
  * @retval none
  */
void W25Q_Init_variables(void)
{
	enable_test = 1;
}
/**
  * @brief set the low cs for the W25Q
  * @param None
  * @retval none
  */
void W25Q_Enable(void)
{
	HAL_GPIO_WritePin(W25Q_CS_GPIO_Port, W25Q_CS_Pin, GPIO_PIN_RESET);
}

/**
  * @brief set the high cs for the W25Q
  * @param None
  * @retval none
  */
void W25Q_Disable(void)
{
	HAL_GPIO_WritePin(W25Q_CS_GPIO_Port, W25Q_CS_Pin, GPIO_PIN_SET);
}

/**
  * @brief Write the command without data of input
  * @param command
  * @retval none
  */
void W25Q_Command_WithoutData(uint8_t command)
{
	if( (command < Max_Command) && (W25_Commands[command].length_in == 0) )
	{
		W25Q_Enable();
		W25Q_Status.status = HAL_SPI_Transmit(SPI_W25Q, &W25_Commands[command].commmand, 1, 1);
		W25Q_Disable();
	}
}

/*Todo Check if can be change this implementation, No have the enoght speed and use multiple time the SPI*/
uint8_t W25Q_Commands_Process(uint8_t command, uint16_t length_int, uint8_t buffer_in[],uint8_t buffer_out[],uint16_t length_out)
{
	uint16_t Ret_val = ERROR;
	uint8_t dummy_buffer[] = {0,0,0,0};
	if( ( (buffer_in != NULL) && (length_int == W25_Commands[command].length_in) && (command <= Max_Command) ) ||
		((W25_Commands[command].Read_Write == 1) && (length_int <= W25Q_WriteBuf) ) )
	{
		W25Q_Enable();
		W25Q_Status.status = HAL_SPI_Transmit(SPI_W25Q, &W25_Commands[command].commmand, 1, 1);
		/*Check to write data*/
		if( (W25_Commands[command].length_in != 0) ||
			( (W25_Commands[command].Read_Write == 1) && (length_int <= W25Q_WriteBuf) ) )
		{
			HAL_SPI_Transmit(SPI_W25Q, buffer_in, length_int, 1);
		}

		if(W25_Commands[command].len_dummy != 0 ) /*Check to read data*/
		{
			W25Q_Status.status = HAL_SPI_Transmit(SPI_W25Q, dummy_buffer, W25_Commands[command].len_dummy, 1);
		}

		if( (length_out > 0) && (W25_Commands[command].Read_Write == 0) )
		{
			if( (length_out <= W25_Commands[command].length_out) ||
					( (command == Read_Data  || command == Read_Data ) && (length_out <= Max_lengtProcess) ) )
			{
				W25Q_Status.status = HAL_SPI_Receive(SPI_W25Q, buffer_out, length_out, 1);
				//W25Q_Status.status = HAL_SPI_Transmit(SPI_W25Q, dummy_buffer, W25_Commands[command].len_dummy, 1);
			}
		}
		Ret_val = SUCCESS;
		W25Q_Disable();
	}
	return Ret_val;
}

uint8_t W25Q_Send_Commands_arr(const uint8_t* Buffer_commands,uint8_t size_buffer)
{
	uint8_t Ret_val = ERROR;
	W25Q_Enable();
	W25Q_Status.status = HAL_SPI_Transmit(SPI_W25Q, Buffer_commands, size_buffer,0);
	W25Q_Disable();
	if(HAL_OK == W25Q_Status.status)
	{
		Ret_val = SUCCESS;
	}
	return Ret_val;
}

uint8_t W25Q_Get_Status(void)
{
	return W25Q_Status.status;
}

uint8_t W25Q_Verify(void)
{
	uint8_t JDEC_ID[5];
	uint8_t status = ERROR;
	status = W25Q_JEDEC_ID(JDEC_ID);

	return status;
}

uint8_t Get_Address_32(uint32_t address,uint8_t* Buffer_address)
{
	uint8_t status = ERROR;
	if(Max_SizeAddress >= address)
	{
		Buffer_address[0] = (address & 0xFF0000 )>> 16;
		Buffer_address[1] = (address & 0XFF00) >> 8;
		Buffer_address[2] = (address & 0XFF);
		status = SUCCESS;
	}
	return status;
}

uint8_t Buffer_combined(uint32_t address,uint8_t* Buffer_data, uint8_t length_data, uint8_t buffer_out[])
{
	uint8_t	 status = ERROR;
	uint8_t  index;
	uint8_t  buffer_address[Size_Address];
	uint8_t  flag_address_add = True;
	uint16_t index_arr = 0;

	status = Get_Address_32(address,buffer_address);

	if(status == SUCCESS)
	{
		for (index = 0; index < (Size_Address + length_data) ; index++)
		{
			if(flag_address_add)
			{
				buffer_out[index] = buffer_address[index_arr];
				index_arr++;
				if(index_arr >= (Size_Address) )
				{
					flag_address_add = False;
					index_arr = 0;
				}
			}
			else if( False == flag_address_add )
			{
				buffer_out[index] = Buffer_data[index_arr];
				index_arr++;
			}
		}
	}
	return status;
}

/*Test eeprom*/
extern void Test_W25Q(void)
{

	if(enable_test)
	{
		uint32_t address = 0;
		uint8_t buffer[] = {1,2,3,4,5,6,7,8};
		uint8_t buffer_out[] = {0,0,0,0};
		uint8_t status = 0 ;

		W25Q_Write_Enable();
		W25Q_Volatile_SR_Write_Enable();
		//W25Q_Page_Program(address,buffer,4);
		//W25Q_Page_Program(address+4,&buffer[4],4);
		W25Q_Read_Status_Register_1(&status);
		if( (status & R1_BUSY ) == 0 )
		{
			W25Q_Read_Data(address,buffer_out,8);
		}

		W25Q_Read_Data(address,buffer_out,8);
/*		W25Q_Write_Enable();
		W25Q_Read_Status_Register_1(&status);
		W25Q_Sector_Erase_4KB(address);*/
		enable_test = 0;

	}


}

/*-----------------Extern functions to handle the W25Q-----------------*/
extern	uint8_t	W25Q_Write_Enable(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Write_Enable,0,&dummy,&dummy,0);

    return Status;
}

extern	uint8_t	W25Q_Volatile_SR_Write_Enable(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Volatile_SR_Write_Enable,0,&dummy,&dummy,0);

    return Status;
}

extern	uint8_t	W25Q_Write_Disable(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Write_Disable,0,&dummy,&dummy,0);

    return Status;
}

extern	uint8_t	W25Q_Release_Power_down_ID(uint8_t *ID)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Release_Power_down_ID,0,&dummy,ID,1);

    return Status;
}

extern	uint8_t	W25Q_Manufacturer_Device_ID(uint8_t* ID)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Manufacturer_Device_ID,0,&dummy,ID,2);

    return Status;
}

extern	uint8_t	W25Q_JEDEC_ID(uint8_t* Jedec_ID)
{
	uint8_t dummy=0xFF;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(JEDEC_ID,0,&dummy,Jedec_ID,3);

    return Status;
}

extern	uint8_t	W25Q_Read_Unique_ID(uint8_t* UID, uint8_t size)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Read_Unique_ID,0,&dummy,UID,size);

    return Status;
}

extern	uint8_t	W25Q_Read_Data(uint32_t Address, uint8_t* Buffer,uint16_t size )
{
	uint8_t Address_buffer[3];
    uint8_t Status = ERROR;
    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Read_Data,3,Address_buffer,Buffer,size);
    }

    return Status;
}

extern	uint8_t	W25Q_Fast_Read(uint32_t Address, uint8_t* Buffer,uint16_t size )
{
	uint8_t Address_buffer[3];
    uint8_t Status = ERROR;
    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Fast_Read,3,Address_buffer,Buffer,size);
    }

    return Status;
}

extern	uint8_t	W25Q_Page_Program(uint32_t Address, uint8_t* Buffer_in,uint16_t size )
{
	uint8_t dummy = 0;
    uint8_t Status = ERROR;
    if(Buffer_combined(Address,Buffer_in,size,W25Q_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Page_Program,(size + Size_Address),W25Q_buffer,&dummy,0);
    }

    return Status;
}

extern	uint8_t	W25Q_Sector_Erase_4KB(uint32_t Address)
{
	uint8_t dummy = 0;
    uint8_t Status = ERROR;
    uint8_t Address_buffer[3];

    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Sector_Erase__4KB,3,Address_buffer,&dummy,0);
    }

    return Status;
}

extern	uint8_t	W25Q_Block_Erase_32KB(uint32_t Address)
{
	uint8_t dummy = 0;
    uint8_t Status = ERROR;
    uint8_t Address_buffer[3];

    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Block_Erase__32KB,3,Address_buffer,&dummy,0);
    }

    return Status;
}

extern	uint8_t	W25Q_Block_Erase_64KB(uint32_t Address)
{
	uint8_t dummy = 0;
    uint8_t Status = ERROR;
    uint8_t Address_buffer[3];

    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Block_Erase__64KB,3,Address_buffer,&dummy,0);
    }

    return Status;
}

extern	uint8_t	W25Q_Chip_Erase(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Chip_Erase,0,&dummy,0,0);

    return Status;
}

extern	uint8_t	W25Q_Read_Status_Register_1(uint8_t* Status)
{
	const uint8_t dummy=0;
    uint8_t Status_fuc = ERROR;

    Status_fuc = W25Q_Commands_Process(Read_Status_Register_1,0,(uint8_t*)&dummy,Status,1);

    return Status_fuc;
}

extern	uint8_t	W25Q_Write_Status_Register_1(uint8_t Status)
{
	uint8_t dummy=0;
    uint8_t Status_fuc = ERROR;

    Status_fuc = W25Q_Commands_Process(Write_Status_Register_1,1,&Status,&dummy,0);

    return Status_fuc;
}

extern	uint8_t	W25Q_Read_Status_Register_2(uint8_t* Status)
{
	uint8_t dummy=0;
    uint8_t Status_fuc = ERROR;

    Status_fuc = W25Q_Commands_Process(Read_Status_Register_2,0,&dummy,Status,1);

    return Status_fuc;
}

extern	uint8_t	W25Q_Write_Status_Register_2(uint8_t Status)
{
	uint8_t dummy=0;
    uint8_t Status_fuc = ERROR;

    Status_fuc = W25Q_Commands_Process(Write_Status_Register_2,1,&Status,&dummy,0);

    return Status_fuc;
}

extern	uint8_t	W25Q_Read_Status_Register_3(uint8_t* Status)
{
	uint8_t dummy = 0;
    uint8_t Status_fuc = ERROR;

    Status_fuc = W25Q_Commands_Process(Read_Status_Register_3,0,(uint8_t*)&dummy,Status,1);

    return Status_fuc;
}

extern	uint8_t	W25Q_Write_Status_Register_3(uint8_t Status)
{
	uint8_t dummy=0;
    uint8_t Status_fuc = ERROR;

    Status_fuc = W25Q_Commands_Process(Write_Status_Register_3,1,&Status,&dummy,0);

    return Status_fuc;
}

extern	uint8_t	W25Q_Read_SFDP_Register(uint8_t Address, uint8_t* Buffer )
{
    uint8_t Status_fuc = ERROR;

    Status_fuc = W25Q_Commands_Process(Read_SFDP_Register,1,&Address,Buffer,1);

    return Status_fuc;
}

extern	uint8_t	W25Q_Erase_Security_Register(uint32_t Address)
{
	uint8_t dummy = 0;
    uint8_t Status = ERROR;
    uint8_t Address_buffer[3];

    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Erase_Security_Register,3,Address_buffer,&dummy,0);
    }

    return Status;
}

extern	uint8_t	W25Q_Program_Security_Register(uint32_t Address, const uint8_t Buffer[],uint16_t size )
{
	uint8_t Address_buffer[3];
    uint8_t Status = ERROR;
    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Program_Security_Register,3,Address_buffer,(uint8_t*)Buffer,size);
    }

    return Status;
}

extern	uint8_t	W25Q_Read_Security_Register(uint8_t Address, uint8_t* Buffer )
{
	uint8_t Address_buffer[3];
    uint8_t Status = ERROR;
    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Read_Security_Register,3,Address_buffer,Buffer,1);
    }

    return Status;
}
extern	uint8_t	W25Q_Global_Block_Lock(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Global_Block_Lock,0,&dummy,&dummy,0);

    return Status;
}
extern	uint8_t	W25Q_Global_Block_Unlock(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Global_Block_Unlock,0,&dummy,&dummy,0);

    return Status;
}

extern	uint8_t	W25Q_Read_Block_Lock(uint32_t Address, uint8_t* Buffer )
{
	uint8_t Address_buffer[3];
    uint8_t Status = ERROR;
    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Read_Block_Lock,3,Address_buffer,Buffer,1);
    }

    return Status;
}

extern	uint8_t	W25Q_Individual_Block_Lock(uint32_t Address)
{
	uint8_t dummy = 0;
    uint8_t Status = ERROR;
    uint8_t Address_buffer[3];

    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Individual_Block_Lock,3,Address_buffer,&dummy,0);
    }

    return Status;
}

extern	uint8_t	W25Q_Individual_Block_Unlock(uint32_t Address)
{
	uint8_t dummy = 0;
    uint8_t Status = ERROR;
    uint8_t Address_buffer[3];

    if(Get_Address_32(Address,Address_buffer) == SUCCESS)
    {
    	Status = W25Q_Commands_Process(Individual_Block_Unlock,3,Address_buffer,&dummy,0);
    }

    return Status;
}
extern	uint8_t	W25Q_Erase_Program_Suspend(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Erase_Program_Suspend,0,&dummy,&dummy,0);

    return Status;
}

extern	uint8_t	W25Q_Erase_Program_Resume(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Erase_Program_Resume,0,&dummy,&dummy,0);

    return Status;
}
extern	uint8_t	W25Q_Power_down(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Power_down,0,&dummy,&dummy,0);

    return Status;
}
extern	uint8_t	W25Q_Enable_Reset(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Enable_Reset,0,&dummy,&dummy,0);

    return Status;
}
extern	uint8_t	W25Q_Reset_Device(void)
{
	uint8_t dummy=0;
    uint8_t Status = ERROR;

    Status = W25Q_Commands_Process(Reset_Device,0,&dummy,&dummy,0);

    return Status;
}
