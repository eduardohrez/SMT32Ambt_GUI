/*
 * SSD1306_lib.c
 *
 *  Created on: 20 abr. 2024
 *      Author: eduar
 */


#include "SSD1306_lib.h"
#include "main.h"

/*Defines*/

#define True 	((uint8_t)1)
#define False	((uint8_t)0)

#define SSD1306_Timeout_I2C				((uint8_t)10)

#define SSD1306_MaskTable_Incremental	((uint8_t)0)
#define SSD1306_MaskTable_BiteMask		((uint8_t)1)

/*Defined status*/
#define SSD1306_OK						((uint8_t)0)
#define SSD1306_ERROR_I2C				((uint8_t)1)


#define SSD1306_NO_COMMAND				((uint8_t)0xFF)

#define SSD1306_NO_TBL_CNT				((uint8_t)0xFF)
#define SSD1306_NO_MASK					((uint8_t)0xFF)

#define SSD1306_LAST_CMD				Charge_Pump_Setting

#define SSD1306_DEFAULT_VALUE			((uint8_t)0xFF)
#define SSD1306_COMMAND_SIZE			((uint8_t)1)

#define SSD1306_MAX_MASK_TABLE			((uint8_t)7)
#define SSD1306_MAX_DATA_INP_SIZE		((uint8_t)1)


/*Types of Data*/
#define SSD1306_CONTENT_VALUES_RESET	((uint8_t)0)
#define SSD13_CONTENT_VALUES_MASK		((uint8_t)1)
#define SSD13_CONTENT_VALUE_MASK_CONT	((uint8_t)2)
#define SSD13_CONTENT_VALUES			((uint8_t)3)
#define SSD13_ONLY_COMMAND				((uint8_t)4)


/*Size of array*/
#define SSD13_SiZE_CO					((uint8_t)1) /*Size control flow*/
/*Defines for control byte */
#define SSD13_CONTROL_BYTE_USER			((uint8_t)0x00)
#define SSD13_CONTROL_BYTE_USER_1		((uint8_t)0x40)

/*Define for command tables typedefs process command data*/
typedef struct Command_table
{
	uint8_t Command;
	uint8_t Table_content;
	uint8_t Mask_Value;
	uint8_t Type_Data;

}SSD1306_Command;

/*Define for content of ranges with reset process command data*/
typedef struct SSD13_Content_ValuesR
{
	uint8_t Renge_Min;
	uint8_t Renge_Max;
	uint8_t Reset_Val;

}SSD13_ContentTableR;

/*Define for content of ranges with mask process command data*/
typedef struct SSD13_Content_Values_M
{
	uint8_t Value;
	uint8_t Mask;

}SSD13_ContentTableM;

/*Define for content of ranges*/
typedef struct SSD13_Content_Values
{
	uint8_t Renge_Min;
	uint8_t Renge_Max;

}SSD13_ContentTable;

/*Define for Mask used in the table*/
typedef struct SSD13_TableMask_Values
{
	uint8_t TypeMask;
	uint8_t Mask_value;

}SSD13_TableMask;

/*Status of the library*/
typedef struct SSD13_LibStatusFlgs
{
	uint8_t Status_LIB;
	uint8_t LastCMD;

}SSD13_LibStatus;

/*Table content_Used*/
typedef struct SSD13_Table_Content_DataSize
{
	const uint8_t *const Table_Select;
	uint8_t	Size_Type;

}SSD13_Table_ContentData_size;

/*Define Variables*/

/*Define structure request command*/
typedef struct SSD13_Req_Command
{
	const uint8_t commandReq;
	uint8_t buffer_data[10];

}SSD13_Req_Struct;

typedef struct SSD13_DataStructCommands
{
	const uint8_t CommandSizeReq;
	const uint8_t MaskRequest;

}SSD13_COmmad_Req;


/*Table of content Start*/

static const SSD1306_Command SSD1306_Command_SSD1306[] =
{
		/*   Command        Table_content     	Mask_Value 				Type_Data*/
		{ (uint8_t)0x81,	(uint8_t)0,			SSD1306_NO_MASK,	SSD1306_CONTENT_VALUES_RESET},	/*0 Set Contrast Control*/
		{ (uint8_t)0xA4,	SSD1306_NO_TBL_CNT,	(uint8_t)0x00,		SSD13_ONLY_COMMAND},			/*1 Entire Display ON*/
		{ (uint8_t)0xA6,	SSD1306_NO_TBL_CNT,	(uint8_t)0x00,		SSD13_ONLY_COMMAND},			/*2 Set Normal_Inverse Display*/
		{ (uint8_t)0xAE,	SSD1306_NO_TBL_CNT,	(uint8_t)0x00,		SSD13_ONLY_COMMAND},			/*3 Set Display ON_OFF*/
		{ (uint8_t)0x26,	(uint8_t)1,			(uint8_t)0x00,		SSD13_CONTENT_VALUES},			/*4 Continuous Horizontal Scroll Setup*/
		{ (uint8_t)0x29,	(uint8_t)2,			(uint8_t)0x00,		SSD13_CONTENT_VALUES},			/*5 Continuous Vertical and Horizontal Scroll Setup*/
		{ (uint8_t)0x2E,	SSD1306_NO_TBL_CNT,	SSD1306_NO_MASK,	SSD13_ONLY_COMMAND},			/*6 Deactivate scroll*/
		{ (uint8_t)0x2F,	SSD1306_NO_TBL_CNT,	SSD1306_NO_MASK,	SSD13_ONLY_COMMAND},			/*7 Activate scroll*/
		{ (uint8_t)0xA3,	(uint8_t)3,			SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*8 Set Vertical Scroll Area*/
		{ (uint8_t)0x00,	SSD1306_NO_TBL_CNT,	(uint8_t)0x04,		SSD13_ONLY_COMMAND},			/*9 Set Lower Column Start Address for Page Addressing Mode*/
		{ (uint8_t)0x10,	SSD1306_NO_TBL_CNT,	(uint8_t)0x04,		SSD13_ONLY_COMMAND},			/*10 Set Higher Column Start Address for Page Addressing Mode*/
		{ (uint8_t)0x20,	(uint8_t)4,			SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*11 Set Memory Addressing Mode*/
		{ (uint8_t)0x21,	(uint8_t)5,			SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*12 Set Column Address*/
		{ (uint8_t)0x22,	(uint8_t)6,			SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*13 Set Page Address*/
		{ (uint8_t)0xB0,	SSD1306_NO_TBL_CNT,	(uint8_t)0x05,		SSD13_ONLY_COMMAND},			/*14 Set Page Start Address for Page Addressing Mode*/
		{ (uint8_t)0x40,	SSD1306_NO_TBL_CNT,	(uint8_t)0x06,		SSD13_ONLY_COMMAND},			/*15 Set Display Start Line*/
		{ (uint8_t)0xA0,	SSD1306_NO_TBL_CNT,	(uint8_t)0x00,		SSD13_ONLY_COMMAND},			/*16 Set Segment Re map*/
		{ (uint8_t)0xA8,	(uint8_t)7,			SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*17 Set Multiplex Ratio*/
		{ (uint8_t)0xC0,	SSD1306_NO_TBL_CNT,	(uint8_t)0x01,		SSD13_ONLY_COMMAND},			/*18 Set COM Output Scan Direction*/
		{ (uint8_t)0xD3,	(uint8_t)8,			SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*19 Set Display Offset*/
		{ (uint8_t)0xDA,	(uint8_t)9,			SSD1306_NO_MASK,	SSD13_CONTENT_VALUE_MASK_CONT},	/*20 Set COM Pins Hardware Configuration*/
		{ (uint8_t)0xD5,	(uint8_t)10,		SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*21 Set Display Clock Divide Ratio Oscillator Frequency*/
		{ (uint8_t)0xD9,	(uint8_t)10,		SSD1306_NO_MASK,	SSD13_CONTENT_VALUES},			/*22 Set Pre charge Period*/
		{ (uint8_t)0xDB,	(uint8_t)11,		SSD1306_NO_MASK,	SSD13_CONTENT_VALUE_MASK_CONT},	/*23 Set VCOMH Deselect Level*/
		{ (uint8_t)0xE3,	SSD1306_NO_TBL_CNT,	SSD1306_NO_MASK,	SSD13_ONLY_COMMAND},			/*24 Command for no operation*/
		{ (uint8_t)0x8D,	(uint8_t)12,		(uint8_t)0x07,		SSD13_CONTENT_VALUE_MASK_CONT},	/*25 Charge Pump Setting*/
};

static const SSD13_ContentTableR Content_Table0 =
{
		/* Renge_Min     Renge_Max     Reset_Val;*/
		(uint8_t)0x00, (uint8_t)0xFF, (uint8_t)0x7F

};

static const SSD13_ContentTable Content_Table1[] =
{
		/*	Renge_Min 		Renge_Max*/
		{(uint8_t)0x00, (uint8_t)0x00,},	/*BYTE_A ( 0 )*/
		{(uint8_t)0x00, (uint8_t)0x07,},	/*BYTE_B ( 1 )*/
		{(uint8_t)0x00, (uint8_t)0x07,},	/*BYTE_C ( 2 )*/
		{(uint8_t)0x00, (uint8_t)0x07,},	/*BYTE_D ( 3 )*/
		{(uint8_t)0x00, (uint8_t)0x00,},	/*BYTE_E ( 4 )*/
		{(uint8_t)0xFF, (uint8_t)0xFF,}	    /*BYTE_F ( 5 )*/
};

static const SSD13_ContentTable Content_Table2[] =
{
		/*	Renge_Min   Renge_Max*/
		{(uint8_t)0x00, (uint8_t)0x00,},	/*BYTE_A ( 0 )*/
		{(uint8_t)0x00, (uint8_t)0x07,},	/*BYTE_B ( 1 )*/
		{(uint8_t)0x00, (uint8_t)0x07,},	/*BYTE_C ( 2 )*/
		{(uint8_t)0x00, (uint8_t)0x07,},	/*BYTE_D ( 3 )*/
		{(uint8_t)0x00, (uint8_t)0x63,}	    /*BYTE_E ( 4 )*/
};

static const SSD13_ContentTable Content_Table3[] =
{
		/*Renge_Min 	Renge_Max*/
		{(uint8_t)0x00, (uint8_t)0x3F},	/*BYTE_A ( 0 )*/
		{(uint8_t)0x00, (uint8_t)0x7F}	/*BYTE_B ( 1 )*/
};

static const SSD13_ContentTable Content_Table4 =
{
		/*Renge_Min 	Renge_Max*/
		(uint8_t)0x00, (uint8_t)0x03	/*BYTE_A ( 0 )*/
};


static const SSD13_ContentTable Content_Table5[] =
{
		/*Renge_Min 	Renge_Max*/
		{(uint8_t)0x00, (uint8_t)0x7F},	/*BYTE_A ( 0 )*/
		{(uint8_t)0x00, (uint8_t)0x7F}	/*BYTE_B ( 1 )*/
};

static const SSD13_ContentTable Content_Table6[] =
{
		/*Renge_Min 	Renge_Max*/
		{(uint8_t)0x00, (uint8_t)0x07},	/*BYTE_A ( 0 )*/
		{(uint8_t)0x00, (uint8_t)0x07}	/*BYTE_B ( 0 )*/
};

static const SSD13_ContentTable Content_Table7 =
{
		/*Renge_Min 	Renge_Max*/
		(uint8_t)0x0F, (uint8_t)0x3F	/*BYTE_A ( 0 )*/
};

static const SSD13_ContentTable Content_Table8 =
{
		/*Renge_Min 	Renge_Max*/
		(uint8_t)0x00, (uint8_t)0x3F	/*BYTE_A ( 0 )*/
};

static const SSD13_ContentTableM Content_Table9 =
{
		/*Renge_Min 	Renge_Max*/
		(uint8_t)0x02, (uint8_t)0x02	/*BYTE_A ( 0 )*/
};


static const SSD13_ContentTable Content_Table10 =
{
		/*Renge_Min 	Renge_Max*/
		(uint8_t)0x00, (uint8_t)0xFF	/*BYTE_A ( 0 )*/
};

static const SSD13_ContentTableM Content_Table11 =
{
		/*Renge_Min 	Renge_Max*/
		(uint8_t)0x00, (uint8_t)0x03	/*BYTE_A ( 0 )*/
};

static const SSD13_ContentTableM Content_Table12 =
{
		/*Renge_Min 	Renge_Max*/
		(uint8_t)0x10, (uint8_t)0x07	/*BYTE_A ( 0 )*/
};

static const uint8_t SSD13_SizeContent[] =
{
		(uint8_t)(sizeof(Content_Table0)/sizeof(Content_Table0) ),    	/*0*/
		(uint8_t)(sizeof(Content_Table1)/sizeof(Content_Table1[0])),	/*1*/
		(uint8_t)(sizeof(Content_Table2)/sizeof(Content_Table2[0])),	/*2*/
		(uint8_t)(sizeof(Content_Table3)/sizeof(Content_Table3[0])),	/*3*/
		(uint8_t)(sizeof(Content_Table4)/sizeof(Content_Table4)),		/*4*/
		(uint8_t)(sizeof(Content_Table5)/sizeof(Content_Table5[0])),	/*5*/
		(uint8_t)(sizeof(Content_Table6)/sizeof(Content_Table6[0])),		/*6*/
		(uint8_t)(sizeof(Content_Table7)/sizeof(Content_Table7)),		/*7*/
		(uint8_t)(sizeof(Content_Table8)/sizeof(Content_Table8)),		/*8*/
		(uint8_t)(sizeof(Content_Table9)/sizeof(Content_Table9)),		/*9*/
		(uint8_t)(sizeof(Content_Table10)/sizeof(Content_Table10)),		/*10*/
		(uint8_t)(sizeof(Content_Table11)/sizeof(Content_Table11)),		/*11*/
		(uint8_t)(sizeof(Content_Table12)/sizeof(Content_Table12)),		/*12*/
};

static const SSD13_COmmad_Req SSD13_AllSizeCommand[] =
{
	/*CommandSizeReq 	MaskRequest */
		{(uint8_t)1,	False},	/*Set Contrast Control*/
		{(uint8_t)0,	True},	/*Entire Display ON*/
		{(uint8_t)0,	True},	/*Set Normal/Inverse Display*/
		{(uint8_t)0,	True},	/*Set Display ON/OFF*/
		{(uint8_t)6,	True},	/*Continuous Horizontal Scroll Setup*/
		{(uint8_t)5,	True},	/*Continuous Vertical and Horizontal Scroll Setup*/
		{(uint8_t)0,	False},	/*Deactivate scroll*/
		{(uint8_t)0,	False},	/*Activate scroll*/
		{(uint8_t)2,	False},	/*Set Vertical Scroll Area*/
		{(uint8_t)0,	True},	/*Set Lower Column Start Address for Page Addressing Mode*/
		{(uint8_t)0,	True},	/*Set Higher Column Start Address for Page Addressing Mode*/
		{(uint8_t)1,	False},	/*Set Memory Addressing Mode*/
		{(uint8_t)2,	False},	/*Set Column Address*/
		{(uint8_t)2,	False},	/*Set Page Address*/
		{(uint8_t)0,	True},	/*Set Page Start Address for Page Addressing Mode*/
		{(uint8_t)0,	True},	/*Set Display Start Line*/
		{(uint8_t)0,	True},	/*Set Segment Re-map */
		{(uint8_t)1,	False},	/*Set Multiplex Ratio*/
		{(uint8_t)0,	True},	/*Set COM Output Scan Direction*/
		{(uint8_t)1,	False},	/*Set Display Offset*/
		{(uint8_t)1,	False},	/*Set COM Pins Hardware Configuration*/
		{(uint8_t)1,	False},	/*Set Display Clock Divide Ratio/Oscillator Frequency*/
		{(uint8_t)1,	False},	/*Set Pre-charge Period*/
		{(uint8_t)1,	False},	/*Set VCOMH Deselect Level*/
		{(uint8_t)0,	False},	/*Command for no operation*/
		{(uint8_t)1,	True}	/*Charge Pump Setting*/

};

/*Table of content End*/

/*Mask table*/
static const SSD13_TableMask SSD13_MaskTable[] =
{
		/*TypeMask            			Mask_value;*/
		{SSD1306_MaskTable_Incremental, (uint8_t)1},
		{SSD1306_MaskTable_Incremental, (uint8_t)8},
		{SSD1306_MaskTable_BiteMask, 	(uint8_t)0x32},
		{SSD1306_MaskTable_BiteMask, 	(uint8_t)0x70},
		{SSD1306_MaskTable_Incremental, (uint8_t)0x0F},
		{SSD1306_MaskTable_Incremental, (uint8_t)0x07},
		{SSD1306_MaskTable_Incremental, (uint8_t)0x3F},
		{SSD1306_MaskTable_BiteMask, 	(uint8_t)0x14}

};

/*Define array table of conetent*/
static const SSD13_Table_ContentData_size SSD13_Table_ContentData[] =
{
		{ (uint8_t*)(&Content_Table0), 	((uint8_t)3) },
		{ (uint8_t*)(&Content_Table1), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table2), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table3), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table4), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table5), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table6), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table7), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table8), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table9), 	((uint8_t)2) },
		{ (uint8_t*)(&Content_Table10), ((uint8_t)2) },
		{ (uint8_t*)(&Content_Table11), ((uint8_t)2) },
		{ (uint8_t*)(&Content_Table12), ((uint8_t)2) }
};



/*Variables no constant*/
I2C_HandleTypeDef *I2C_Handler;

SSD13_LibStatus SSD13_Stat_Lib;

uint8_t test_var;

uint8_t SSD13_ControlByte;

/*Functions static*/
/*Function to check the status data input for the data content*/
static ErrorStatus SSD13_Table_PreconditionsCheck(uint8_t command_process, uint8_t *buffer,uint8_t size_buffer);
/*Function to check the status of mask compare*/
static ErrorStatus SSD13_Verify_MaskConditions(uint8_t Mask_Defined, uint8_t* Mask_in);

/*Process the general commands*/
static ErrorStatus SSD13_Request_Command(uint8_t Command, uint8_t *Data_request,uint8_t sizeBuffer,uint8_t Reset_Value);
/*Process write on lcd by number of pixels*/
static ErrorStatus SSD13_Write_ByNumber_Pix(void); /*Todo check*/

/*Process the all command with the contentTable*/
static uint8_t SSD13_Process_ContentTable(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff);
/*Process the all command with the contentTableR*/
static uint8_t SSD13_Process_ContentTableR(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff, uint8_t Reset);
/*Process the all command with the contentTableM*/
static uint8_t SSD13_Process_ContentTableM(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff);
/*Process the all command with the SSD13_TableMask*/
static uint8_t SSD13_Process_SSD13_ComandMask(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff);
/*Process only commands*/
static ErrorStatus SSD13_Process_OnlyCmd(uint8_t command_process, uint8_t MaskProcess);


/*Array for functions to process the commands "Array of functions"*/
static const void* SSD13_Table_Fcnt_ProcessCMD[] =
{
		SSD13_Process_ContentTableR,
		SSD13_Process_SSD13_ComandMask,
		SSD13_Process_ContentTableM,
		SSD13_Process_ContentTable,
		SSD13_Process_OnlyCmd
};

/*-------------------Implementation-------------------*/

void SSD13_Init(void)
{
	/*Init the variables*/

	I2C_Handler = Get_I2C_BASE();
	SSD13_Stat_Lib.Status_LIB = SSD1306_OK;
	SSD13_Stat_Lib.LastCMD = SSD1306_NO_COMMAND;
	SSD13_ControlByte = SSD13_CNTR_BTE_CLEAR;

	if(I2C_Handler == NULL)
	{
		SSD13_Stat_Lib.Status_LIB = SSD1306_ERROR_I2C;
	}
	else
	{
		SSD13_Stat_Lib.Status_LIB = SSD1306_OK;
	}
}


/*TODO test here */
void SSD13_TestLib(void)
{
/*	uint8_t arr_test[10];
	Set data for Continuous_Horizontal_Scroll_Setup
	arr_test[0] = 0x01;
	arr_test[1] = 0x00;
	arr_test[2] = 0x02;
	arr_test[3] = 0x07;
	arr_test[4] = 0x00;
	arr_test[5] = 0xFF;
	test all commands
	Todo test SSD13_Process_ContentTableR
	arr_test[0] = 0x55;
	(void)SSD13_Request_Command(Set_Contrast_Control,arr_test,1,PRJ_u8_ONE);
	Todo test SSD13_Process_SSD13_ComandMask
	arr_test[0] = 0x01;
	(void)SSD13_Request_Command(Set_Display_ON_OFF,arr_test,1,PRJ_u8_ZERO);
	Todo test SSD13_Process_ContentTableM
	arr_test[0] = 0x12;
	(void)SSD13_Request_Command(Set_COM_Pins_Hardware_Configuration,arr_test,1,PRJ_u8_ZERO);
	Todo test SSD13_Process_ContentTable
	arr_test[0] = (uint8_t)50;
	arr_test[1] = (uint8_t)35;
	(void)SSD13_Request_Command(Set_Column_Address,arr_test,2,PRJ_u8_ZERO);
	Todo test SSD13_Process_OnlyCmd
	(void)SSD13_Request_Command(Set_Higher_Column_Start_Address_for_Page_Addressing_Mode,arr_test,PRJ_u8_ZERO,PRJ_u8_ZERO);*/

	/*-----------------------TEST NEW LIB-------------------------*/

/*	SSD1306_CMD_Set_Normal_Inverse_Display Testcmd2;
	Testcmd2.Set_Mask = 0x01;

	SSD13_Request_CMD_Struct(&Testcmd2,Set_Normal_Inverse_Display);

	Check cmd 27
	SSD1306_CMD_Continuous_Horizontal_Scroll_Setup TestCmd4;
	TestCmd4.Set_Mask = Left_Horizontal;
	TestCmd4.DUMMY_A = PRJ_u8_ZERO;
	TestCmd4.Start_Page_address = 0x00;
	TestCmd4.Frames_Frequency = 0x00;
	TestCmd4.End_Page_Address = 0x07;
	TestCmd4.DUMMY_E = PRJ_u8_ZERO;
	TestCmd4.DUMMY_F = 0xFF;

	SSD13_Request_CMD_Struct(&TestCmd4,Continuous_Horizontal_Scroll_Setup);*/
}



/**
  * @brief  Check the preconditions of arguments for process the table .
  * @retval None
  */

static ErrorStatus SSD13_Table_PreconditionsCheck(uint8_t command_process, uint8_t *buffer,uint8_t size_buffer)
{
	ErrorStatus Status_Conditions = ERROR ;
	uint8_t Size_nedeed ;

	if( (command_process <= SSD1306_LAST_CMD) && (buffer != NULL) )
	{
		Size_nedeed = SSD13_SizeContent[ SSD1306_Command_SSD1306[command_process].Table_content];

		if(Size_nedeed == size_buffer)
		{
			Status_Conditions = SUCCESS;
		}
	}

	return Status_Conditions;
}

/**
  * @brief  Used for process the Mask input.
  * @retval error status of mask check
  */
static ErrorStatus SSD13_Verify_MaskConditions(uint8_t Mask_Defined, uint8_t* Mask_in)
{
	ErrorStatus status_process = ERROR ;
	uint8_t value_Mask;
	if( (Mask_in != NULL) && (Mask_Defined < SSD1306_MAX_MASK_TABLE) )
	{
		value_Mask = SSD13_MaskTable[Mask_Defined].Mask_value;
		if( ((uint8_t)(~(value_Mask)) & *Mask_in) == PRJ_u8_ZERO )
		{
			status_process = SUCCESS;
		}
		else
		{
			/*Error check mask*/
		}
	}
	return status_process;
}

/**
  * @brief  Request command to process.
  * @param  Command: Command to I2C
  * @param  Data_request: Data to need send with the command
  * @param  sizeBuffer: size of the data request
  * @retval None
  */
static ErrorStatus SSD13_Request_Command(uint8_t Command, uint8_t *Data_request,uint8_t sizeBuffer,uint8_t Reset_Value)
{
	uint8_t	(*Get_function)(uint8_t, uint8_t*,uint8_t ) = NULL;

	ErrorStatus Stat_Process = ERROR;

	if( (Command <= SSD1306_LAST_CMD) && (Data_request != NULL) )
	{

		if( (SSD1306_Command_SSD1306[Command].Type_Data == SSD13_CONTENT_VALUES_MASK) || (SSD1306_Command_SSD1306[Command].Type_Data == SSD13_CONTENT_VALUE_MASK_CONT) ||
			(SSD1306_Command_SSD1306[Command].Type_Data == SSD13_CONTENT_VALUES) )
		{
			Get_function = (SSD13_Table_Fcnt_ProcessCMD[SSD1306_Command_SSD1306[Command].Type_Data]);
			Stat_Process = Get_function(Command,Data_request, sizeBuffer);
		}
		else if(SSD1306_Command_SSD1306[Command].Type_Data == SSD1306_CONTENT_VALUES_RESET)
		{
			Stat_Process = SSD13_Process_ContentTableR(Command, Data_request, sizeBuffer,Reset_Value);
		}
		else
		{
			Stat_Process = SSD13_Process_OnlyCmd( Command, *Data_request);
		}
	}
	else
	{
		/*Is already set the error*/
	}
	return Stat_Process;
}

/**
  * @brief  Request command to process.
  * @param  Command: Process only the command to send I2C
  * @param  Data_request: Data to need send with the command
  * @retval Check if was correct the value
  */
static ErrorStatus SSD13_Process_OnlyCmd(uint8_t command_process, uint8_t MaskProcess)
{
	/*Send to I2C command*/
	ErrorStatus Status_Process = ERROR;
	uint8_t Mask_Type = SSD1306_Command_SSD1306[command_process].Mask_Value;
	uint8_t Command[SSD1306_COMMAND_SIZE + SSD13_SiZE_CO];

	Command[PRJ_u8_ZERO] = SSD13_ControlByte; /*Control byte*/
	Command[PRJ_u8_ONE] = SSD1306_Command_SSD1306[command_process].Command;

	/*Add control byte*/

	if( Mask_Type != SSD1306_NO_MASK)
	{
		if(SSD13_Verify_MaskConditions(Mask_Type,&MaskProcess) == SUCCESS)
		{
			Command[PRJ_u8_ONE] |= MaskProcess;
			Status_Process = HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, &Command[0], 2, SSD1306_Timeout_I2C);
		}
		else
		{
			/*Is already error*/
		}
	}
	else
	{
		Status_Process = HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, &Command[0], 2, SSD1306_Timeout_I2C);
	}
	return Status_Process;
}


/**
  * @brief  Used for process the SSD13_ContentTable.
  * @retval None
  */
static uint8_t SSD13_Process_ContentTable(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff )
{
	uint8_t SizeContent =  SSD13_SizeContent[SSD1306_Command_SSD1306[command_process].Table_content];
	uint8_t Masktype =	SSD1306_Command_SSD1306[command_process].Mask_Value;
	uint8_t BuldCmd = PRJ_u8_ZERO;
	SSD13_ContentTable *Table_content;
	uint8_t type_command;
	uint8_t index;
	uint8_t correct_range = SUCCESS;

	if(command_process < SSD1306_LAST_CMD)
	{

		/*The command can be process*/
		type_command = SSD1306_Command_SSD1306[command_process].Table_content;
		uint8_t	Buffer_Out[SizeContent + SSD1306_COMMAND_SIZE + SSD13_SiZE_CO];
		Table_content =  (SSD13_ContentTable*)SSD13_Table_ContentData[type_command].Table_Select;


		/*Check command mask*/
		if( Masktype != SSD1306_NO_MASK )
		{
			correct_range = SSD13_Verify_MaskConditions(Masktype,Buffer_inp);
			BuldCmd = SSD1306_Command_SSD1306[command_process].Command | *Buffer_inp;
			Buffer_inp++;
		}
		else
		{
			BuldCmd = SSD1306_Command_SSD1306[command_process].Command;
		}

		if(SizeContent == size_buff)
		{
			for (index = PRJ_u8_ZERO; index < SizeContent; index++)
			{
				if( (Buffer_inp[index] >= Table_content[index].Renge_Min) &&
					Buffer_inp[index] <= Table_content[index].Renge_Max)
				{
					Buffer_Out[index+2] = Buffer_inp[index];
				}
				else
				{
					correct_range |= ERROR;
					break;
				}
			}
		}


		if(correct_range == SUCCESS)
		{
			/*Generate the command*/
			/*Set the command */
			Buffer_Out[PRJ_u8_ZERO] = SSD13_ControlByte; /*Control byte*/
			Buffer_Out[PRJ_u8_ONE] = BuldCmd; /*Command*/

			/*Check error of I2C*/
			HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, Buffer_Out, GLB_Usr_Array_Size_uint8(Buffer_Out), SSD1306_Timeout_I2C);
		}
	}

	return PRJ_u8_ZERO;
}

/**
  * @brief  Used for process the SSD13_ContentTableR.
  * @retval None
  */
static uint8_t SSD13_Process_ContentTableR(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff, uint8_t Reset)
{
	const SSD13_ContentTableR *Table_Values = NULL;
	uint8_t type_command;

	ErrorStatus preconditions = SSD13_Table_PreconditionsCheck(command_process, Buffer_inp, size_buff);

	if(preconditions == SUCCESS)
	{

		uint8_t command_build[ SSD13_SizeContent[command_process] + SSD1306_COMMAND_SIZE + SSD13_SiZE_CO];
		uint8_t size_command = SSD13_SizeContent[command_process] + SSD1306_COMMAND_SIZE + SSD13_SiZE_CO;
		type_command = SSD1306_Command_SSD1306[command_process].Table_content;

		Table_Values = (SSD13_ContentTableR*)SSD13_Table_ContentData[type_command ].Table_Select;

		/*Start to build the command*/
		if( True == Reset )
		{
			command_build[PRJ_u8_ZERO] = SSD13_ControlByte; /*Control byte*/
			command_build[PRJ_u8_ONE] = SSD1306_Command_SSD1306[command_process].Command;
			command_build[2] = Table_Values->Reset_Val;
		}
		else
		{
			command_build[PRJ_u8_ZERO] = SSD13_ControlByte; /*Control byte*/
			command_build[PRJ_u8_ONE] = SSD1306_Command_SSD1306[command_process].Command;
			command_build[2] = Buffer_inp[PRJ_u8_ZERO];
		}
		/*send the I2C command  */
		HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, command_build, size_command, SSD1306_Timeout_I2C);
	}
	return preconditions;
}


/**
  * @brief  Used for process the SSD13_ContentTableM.
  * @retval Status of the send command
  */
static uint8_t SSD13_Process_ContentTableM(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff)
{
	const SSD13_ContentTableM *Table_Values = NULL;
	uint8_t type_command;

	ErrorStatus preconditions = SSD13_Table_PreconditionsCheck(command_process, Buffer_inp, size_buff);
	if(preconditions == SUCCESS)
	{
		uint8_t Command_build[size_buff + SSD1306_COMMAND_SIZE + SSD13_SiZE_CO];
		/*Get the size base on table content*/
		//const uint8_t size_command = SSD13_SizeContent[SSD1306_Command_SSD1306[command_process].Table_content] + SSD1306_COMMAND_SIZE;
		type_command = SSD1306_Command_SSD1306[command_process].Table_content;
		Table_Values = (SSD13_ContentTableM*) SSD13_Table_ContentData[type_command].Table_Select;
		SSD13_TableMask Mask_value = SSD13_MaskTable[Table_Values->Mask];
		/*Check the mask*/
		if( ((uint8_t)(~(Mask_value.Mask_value)) & *Buffer_inp) == PRJ_u8_ZERO )
		{
			Command_build[PRJ_u8_ZERO] = SSD13_ControlByte; /*Control byte*/
			Command_build[PRJ_u8_ONE] = SSD1306_Command_SSD1306[command_process].Command;
			Command_build[2] = *Buffer_inp;
			/*Send tO i2c*/
			HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, Command_build, GLB_Usr_Array_Size_uint8(Command_build), SSD1306_Timeout_I2C);
		}
		else
		{
			/*Mask no is correct*/
			preconditions = ERROR;
		}

	}
	return preconditions ;
}


/**
  * @brief  Used for process the SSD13_TableMask.
  * @retval Status of the send command
  */
static uint8_t SSD13_Process_SSD13_ComandMask(uint8_t command_process, uint8_t *Buffer_inp,uint8_t size_buff)
{
	ErrorStatus status_mask = ERROR;
	uint8_t mask_type;

	if( (command_process <= SSD1306_LAST_CMD) )
	{
		mask_type = SSD1306_Command_SSD1306[command_process].Mask_Value;

		const uint8_t size_command = SSD1306_COMMAND_SIZE + SSD13_SiZE_CO;
		uint8_t command_buildI2C[SSD1306_COMMAND_SIZE + SSD13_SiZE_CO];

		status_mask = SSD13_Verify_MaskConditions(mask_type,Buffer_inp );

		if(status_mask == SUCCESS )
		{
			command_buildI2C[PRJ_u8_ZERO] =  SSD13_ControlByte; /*Control byte*/
			command_buildI2C[PRJ_u8_ONE] =  SSD1306_Command_SSD1306[command_process].Command | *Buffer_inp;

			/*sent the command I2C*/
			HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, command_buildI2C, size_command, SSD1306_Timeout_I2C);
		}
	}
	return status_mask;
}

/**
  * @brief  Used for process the SSD13_Request_CMD_Struct.
  * @retval Status of the send command
  */

ErrorStatus SSD13_Request_CMD_Struct( void *Command_Struct ,uint8_t Command_Select)
{
	ErrorStatus Status_REQ = ERROR;
	uint8_t SizeCommand = SSD13_AllSizeCommand[Command_Select].CommandSizeReq;
	uint8_t *Buffer_CMD = (uint8_t*)Command_Struct;

	if(Command_Struct != NULL)
	{
		Status_REQ = SSD13_Request_Command(Command_Select,Buffer_CMD,SizeCommand,False);
	}

	return Status_REQ;
}

/**
  * @brief  used for write in the display.
  * @retval Status of the send command
  */
ErrorStatus SSD13_Write_BufferSelect(uint8_t *BufferPoint, uint16_t size)
{
	uint8_t send_CMD[]={SSD13_ControlByte,0x00};
	ErrorStatus Status = SUCCESS;
	uint16_t Index;

	size = size > SSD1306_SIZE_DATA_BYTES ? SSD1306_SIZE_DATA_BYTES : size;

	for (Index = PRJ_u8_ZERO; Index < size; Index++)
	{
		send_CMD[PRJ_u8_ONE] = BufferPoint[Index];
		if(HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, send_CMD, 0x02, SSD1306_Timeout_I2C) != HAL_OK)
		{
			Status = ERROR;
			break;
		}
	}

	return Status;
}

/**
  * @brief  used for write in the display.
  * @retval Status of the send command
  */
extern ErrorStatus SSD13_Write_ValueTimes(uint8_t value, uint16_t Times)
{
	uint8_t send_CMD[]={SSD13_ControlByte,value};
	ErrorStatus Status = SUCCESS;
	uint16_t Index;

	Times = Times > SSD1306_SIZE_DATA_BYTES ? SSD1306_SIZE_DATA_BYTES : Times;

	for (Index = 0; Index < Times; Index++)
	{
		if(HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, send_CMD, 0x02, SSD1306_Timeout_I2C) != HAL_OK)
		{
			Status = ERROR;
			break;
		}
	}
	return Status;
}

/*To set which is the byte to sent for control byte*/
extern ErrorStatus SSD13_Set_ControlByte(uint8_t ControlByte)
{
	ErrorStatus StatusReq = ERROR;

	if( ~(ControlByte | (SSD13_CNTR_BTE_CO | SSD13_CNTR_BTE_DC)) == ~(SSD13_CNTR_BTE_CO | SSD13_CNTR_BTE_DC) )
	{
		SSD13_ControlByte = ControlByte;
		StatusReq = SUCCESS;
	}
	else
	{
		/*Already error*/
	}

	return StatusReq;
}

extern uint16_t SSD13_Generate_Size_Continus_CMD(uint16_t size)
{
	return size + PRJ_u8_ONE;
}

extern ErrorStatus SSD13_Write_Buff_IMGFrames(SSD1306_CMD_ImageLoad BufferFrames[], uint16_t SizeBuffer)
{
	uint8_t send_CMD[]={SSD13_ControlByte,0x00};
	ErrorStatus Status = SUCCESS;
	uint16_t Index;
	uint8_t TimesSendPix;

	SizeBuffer = SizeBuffer > SSD1306_SIZE_DATA_BYTES ? SSD1306_SIZE_DATA_BYTES : SizeBuffer;

	for (Index = PRJ_u8_ZERO; Index < SizeBuffer; Index++)
	{
		for (TimesSendPix = PRJ_u8_ZERO; TimesSendPix < BufferFrames->SSD1306_TimesWrite; TimesSendPix++)
		{
			send_CMD[PRJ_u8_ONE] = BufferFrames->SSD1306_Value;
			if(HAL_I2C_Master_Transmit(I2C_Handler, SSD1306_ADDR_W, send_CMD, 0x02, SSD1306_Timeout_I2C) != HAL_OK)
			{
				Status = ERROR;
				break;
			}
		}
		BufferFrames++;
	}

	return Status;
}

