/*
 * SSD1306_iMG_CNG.c
 *
 *  Created on: 20 jul. 2024
 *      Author: eduar
 */

#include "SSD1306_IMG_CNG.h"
#include "GLB_User_Defines.h"

/*Defines*/
#define SSD1306_PixelPerPage_Column ((uint8_t)8)
#define SSD1306_MaxDataSend			((uint16_t)1024)

const SSD1306_IMG_Init_LCD_CNF SSD1306_Init_Default_CNFG =
		{
				{0x3F},					/*Init_Cnf_Set_Multiplex_Ratio*/
				{0x00},					/*Init_Cnf_Set_Display_Offset*/
				{0x00},					/*Init_Cnf_Set_Display_Start_Line*/
				{column_address_127},	/*Init_Cnf_Set_Segment_Re_map*/
				{COM_remapped_mode},	/*Init_Cnf_Set_COM_Output_Scan_Direction*/
				{0x12},					/*Init_Cnf_Set_COM_Pins_Hardware_Configuration Modified instead say data sheet*/
				{0xFF},					/*Init_Cnf_Set_Contrast_Control*/
				{Resume_RAM},			/*Init_Cnf_Set_Entire_Display_ON*/
				{Normal_display},		/*Init_Cnf_Set_Normal_Inverse_Display*/
				{0x80},					/*Init_Cnf_Set_Display_Clock_Divide*/
				{0x14},					/*Init_Cnf_Set_Charge_Pump_Setting TODO test this*/
				{Display_ON},			/*Init_Cnf_Set_Display_ON_OFF*/

		};

/*Size of structures and commands*/
const SSD1306_IMG_Size_CMD_SEND	SSD1306_In_Size_CMD[] =
{
		{sizeof(SSD1306_CMD_Set_Multiplex_Ratio),					Set_Multiplex_Ratio},
		{sizeof(SSD1306_CMD_Set_Display_Offset),					Set_Display_Offset},
		{sizeof(SSD1306_CMD_Set_Display_Start_Line),				Set_Display_Start_Line},
		{sizeof(SSD1306_CMD_Set_Segment_Re_map),					Set_Segment_Re_map},
		{sizeof(SSD1306_CMD_Set_COM_Output_Scan_Direction),			Set_COM_Output_Scan_Direction},
		{sizeof(SSD1306_CMD_Set_COM_Pins_Hardware_Configuration),	Set_COM_Pins_Hardware_Configuration},
		{sizeof(SSD1306_CMD_Set_Contrast_Control),					Set_Contrast_Control},
		{sizeof(SSD1306_CMD_Entire_Display_ON),						Entire_Display_ON},
		{sizeof(SSD1306_CMD_Set_Normal_Inverse_Display),			Set_Normal_Inverse_Display},
		{sizeof(SSD1306_CMD_Set_Display_Clock_Divide_Ratio_Oscillator_Frequency),Set_Display_Clock_Divide_Ratio_Oscillator_Frequency},
		{sizeof(SSD1306_CMD_Set_Charge_Pump_Setting),				Charge_Pump_Setting},
		{sizeof(SSD1306_CMD_Set_Display_ON_OFF),					Set_Display_ON_OFF}
};

/*Configure the commands to send*/
const SSD1306_IMG_Displ_CNF_Imag_CMD SSD1306_IMG_Displ_CNF_Imag_CMD_Defualt =
{
		{0x00},
		{(uint8_t)0,(uint8_t)127 },
		{(uint8_t)0,(uint8_t)7 }
};

const SSD1306_IMG_Size_CMD_SEND SSD1306_CNF_Imag_SIZE_CMD[] =
{
		{sizeof(SSD1306_CMD_Set_Memory_Addressing_Mode), 								Set_Memory_Addressing_Mode},
		{sizeof(SSD1306_CMD_Set_Column_Address), 										Set_Column_Address},
		{sizeof(SSD1306_CMD_Set_Page_Address), 											Set_Page_Address},
};


/*Variables to use in the code*/

/*Save the data of user initial configuration*/
SSD1306_IMG_Init_LCD_CNF SSD1306_Init_User_CNF;
/*Save the data of user display configuration*/
SSD1306_IMG_Displ_CNF_Imag_CMD SSD1306_Display_CNF;

/*Check number of pixels configured*/
static uint16_t SSD1306_Number_Pixels_cnf;
static uint16_t SSD1306_Number_CMD;

uint8_t SSD1306_Flag_UserConf;

uint8_t SSD1306_BufferImag[128*8];

/*Declare functions*/

static ErrorStatus SSD1306_IMG_Initialize_Display(const SSD1306_IMG_Size_CMD_SEND *Init_CNF,uint8_t *Arr_command,uint8_t Number_Commands);

static void SSD1306_IMG_Claculate_Pixels(void);

/*Initial functions*/
ErrorStatus Init_SSD1306IMG_CNF(SSD1306_IMG_Select_CNF Configuration,SSD1306_IMG_Init_LCD_CNF * InputConfig)
{
	ErrorStatus Init_Status = ERROR;

	Init_Status = SSD13_Set_ControlByte(SSD13_CNTR_BTE_CLEAR);

	if(Init_Status == SUCCESS)
	{
		if( (Configuration == SSD1306_IMG_CNF_USER) && (InputConfig != NULL))
		{
			Init_Status = SSD1306_IMG_Initialize_Display(SSD1306_In_Size_CMD, (uint8_t*)InputConfig ,GLB_Usr_Array_Size_uint8(SSD1306_In_Size_CMD) ); /*User config*/
		}
		else
		{
			if( SSD1306_In_Size_CMD != NULL  ) /*Prevent for modification in the code*/
			{
				Init_Status = SSD1306_IMG_Initialize_Display(SSD1306_In_Size_CMD, (uint8_t*)&SSD1306_Init_Default_CNFG, GLB_Usr_Array_Size_uint8(SSD1306_In_Size_CMD)); /*Default configuration*/
			}
		}
	}

	return Init_Status;
}

/*Load the configuration of initial conf*/
void SSD1306_IMG_UserLoadCNF(SSD1306_IMG_Init_LCD_CNF SSD1306_IMG_CNF)
{
	SSD1306_Init_User_CNF = SSD1306_IMG_CNF;
}

/*Initialize display load the configuration */
ErrorStatus SSD1306_IMG_Initialize_Display(const SSD1306_IMG_Size_CMD_SEND *Init_CNF,uint8_t *Arr_command,uint8_t Number_Commands)
{
	ErrorStatus StatusInit = SUCCESS;
	uint8_t index;

	for (index = PRJ_u8_ZERO; index < Number_Commands; index++)
	{
		StatusInit = SSD13_Request_CMD_Struct((void *)Arr_command,Init_CNF[index].CMD);
		Arr_command += Init_CNF[index].SizeCMD;
		if(StatusInit == ERROR)
		{
			break;
		}
	}
	return StatusInit;
}

/*Configure the lcd to how display the image*/
ErrorStatus SSD1306_IMG_Configure_Disp_Image(SSD1306_IMG_Select_CNF Configuration ,SSD1306_IMG_Displ_CNF_Imag_CMD *LoadConf)
{
	ErrorStatus StateConf = ERROR;

	StateConf = SSD13_Set_ControlByte(SSD13_CNTR_BTE_CLEAR);

	if((StateConf == SUCCESS) )
	{
		if( (Configuration == SSD1306_IMG_CNF_USER) && (LoadConf != NULL))
		{
			SSD1306_Display_CNF = *LoadConf;
			StateConf = SSD1306_IMG_Initialize_Display( SSD1306_CNF_Imag_SIZE_CMD, (uint8_t*)LoadConf, GLB_Usr_Array_Size_uint8(SSD1306_CNF_Imag_SIZE_CMD));

		}
		else
		{
			StateConf = SSD1306_IMG_Initialize_Display( SSD1306_CNF_Imag_SIZE_CMD, (uint8_t*)&SSD1306_IMG_Displ_CNF_Imag_CMD_Defualt, GLB_Usr_Array_Size_uint8(SSD1306_CNF_Imag_SIZE_CMD));
			LoadConf = ( SSD1306_IMG_Displ_CNF_Imag_CMD *)&SSD1306_IMG_Displ_CNF_Imag_CMD_Defualt;
		}

		SSD1306_Display_CNF.Disp_CNF_Set_Column_Address = LoadConf->Disp_CNF_Set_Column_Address;
		SSD1306_Display_CNF.Disp_CNF_Set_Page_Address = LoadConf->Disp_CNF_Set_Page_Address;

		SSD1306_IMG_Claculate_Pixels();
	}

	return StateConf;
}

void SSD1306_IMG_Claculate_Pixels(void)
{
	SSD1306_Number_CMD = (SSD1306_Display_CNF.Disp_CNF_Set_Column_Address.Column_end_Address_Range - SSD1306_Display_CNF.Disp_CNF_Set_Column_Address.Column_start_Address_Range) + PRJ_u8_ONE ;
	SSD1306_Number_CMD = SSD1306_Number_CMD * ( PRJ_u8_ONE + (SSD1306_Display_CNF.Disp_CNF_Set_Page_Address.Page_end_Address_Range - SSD1306_Display_CNF.Disp_CNF_Set_Page_Address.Page_start_Address_Range) );
	SSD1306_Number_Pixels_cnf = SSD1306_Number_CMD * SSD1306_PixelPerPage_Column;

}


ErrorStatus SSD1306_IMG_SetColumnIndex(uint8_t Initial, uint8_t Final)
{
	SSD1306_CMD_Set_Column_Address Colum_selection = {Initial,Final};
	ErrorStatus Status_Error = ERROR;

	SSD13_Set_ControlByte(SSD13_CNTR_BTE_CLEAR);	/*Send data like commands*/
	if(SSD13_Request_CMD_Struct((void*)&Colum_selection,Set_Column_Address) == SUCCESS)
	{
		SSD1306_Display_CNF.Disp_CNF_Set_Column_Address = Colum_selection;
		SSD1306_IMG_Claculate_Pixels();
		Status_Error = SUCCESS;
	}
	else
	{
		/*Error*/
	}

	return Status_Error;
}


ErrorStatus SSD1306_IMG_SetRowIndex(uint8_t Initial, uint8_t Final)
{
	SSD1306_CMD_Set_Page_Address Addres_Set = {Initial,Final};
	ErrorStatus Status_Error = ERROR;

	SSD13_Set_ControlByte(SSD13_CNTR_BTE_CLEAR);	/*Send data like commands*/
	if( SSD13_Request_CMD_Struct((void*)&Addres_Set,Set_Page_Address) )
	{
		SSD1306_Display_CNF.Disp_CNF_Set_Page_Address = Addres_Set;
		SSD1306_IMG_Claculate_Pixels();
		Status_Error = SUCCESS;
	}
	else
	{
		/*Error*/
	}

	return Status_Error;
}

ErrorStatus SSD1306_IMG_Write_Image(uint8_t *BufferImage, uint16_t size_Buff)
{
	ErrorStatus Status_Req = ERROR;

	if(size_Buff <= SSD1306_Number_CMD )
	{
		SSD13_Set_ControlByte(SSD13_CNTR_BTE_DC);	/*Send data like commands*/
		SSD13_Write_BufferSelect(BufferImage,size_Buff);
		Status_Req = SUCCESS;
	}

	return Status_Req;
}

/*Clear all lcd put on 0 all columns*/
ErrorStatus SSD1306_IMG_Clear_LCD(void)
{
	SSD1306_IMG_SetColumnIndex(0,SSD1306_MAX_COLUMN_INDEX);
	SSD1306_IMG_SetRowIndex(0,SSD1306_MAX_ROW_INDEX);
	SSD13_Set_ControlByte(SSD13_CNTR_BTE_DC);
	SSD13_Write_ValueTimes(0,SSD1306_MaxDataSend);
	return SUCCESS;
}

/*Clear all lcd put on 0xFF all columns*/
ErrorStatus SSD1306_IMG_Fill_LCD(void)
{
	SSD1306_IMG_SetColumnIndex(0,SSD1306_MAX_COLUMN_INDEX);
	SSD1306_IMG_SetRowIndex(0,SSD1306_MAX_ROW_INDEX);
	SSD13_Set_ControlByte(SSD13_CNTR_BTE_DC);
	SSD13_Write_ValueTimes(0xFF,SSD1306_MaxDataSend);
	return SUCCESS;
}

void SSD1306_IMG_Get_LimitationsLCD(uint16_t *Limit_X, uint16_t *Limit_Y)
{
	*Limit_X = SSD1306_MAX_COLUMN_INDEX + PRJ_u8_ONE;
	*Limit_Y = (SSD1306_MAX_ROW_INDEX + PRJ_u8_ONE) * (SSD1306_PIX_PER_ROW + PRJ_u8_ONE);
}

/*Draw a image on LCD*/
ErrorStatus SSD1306_IMG_Draw_IMG_BY_Syst(SSD1306_IMG_SetArea_Syst cords,uint8_t *IMG_Buffer, uint16_t SizeBuffer)
{
	ErrorStatus process_Stat = ERROR;
	SSD1306_IMG_SetColumnIndex(cords.SSD1306_IMG_Column_Str ,cords.SSD1306_IMG_Column_End);
	SSD1306_IMG_SetRowIndex(cords.SSD1306_IMG_ROW_Str,cords.SSD1306_IMG_ROW_End);
	SSD13_Set_ControlByte(SSD13_CNTR_BTE_DC);
	if( (IMG_Buffer != NULL) /*&&
		 (SSD1306_Number_CMD == SizeBuffer )*/ ) /*Check the data to write is the same that area to write to avoid show a wrong image*/
	{
		process_Stat = SSD1306_IMG_Write_Image(IMG_Buffer, SizeBuffer);
	}
	else
	{

	}
	return process_Stat;
}

extern ErrorStatus SSD1306_IMG_Draw_IMGMOV_EADP(SSD1306_CMD_IMGStruct_Address *BufferIMGMOV,SSD1306_CMD_SetArea_Syst InitialCords)
{
	ErrorStatus process_Stat = ERROR;
	uint8_t ColumnIndexStar = PRJ_u8_ZERO, ColumnIndexEnd = PRJ_u8_ZERO;
	uint8_t RowIndexStar = PRJ_u8_ZERO, RowIndexEnd = PRJ_u8_ZERO;

	if(BufferIMGMOV != NULL)
	{
		/*Fix this */
		if(BufferIMGMOV->SSD1306_SysCordsDraw->ApplyOfset == PRJ_u8_ONE)
		{
			ColumnIndexStar = (InitialCords.SSD1306_IMG_Column_Str + BufferIMGMOV->SSD1306_SysCordsDraw->SetCordsOfst.SSD1306_IMG_Column_Str);
			ColumnIndexEnd = ((BufferIMGMOV->SSD1306_SysCordsDraw->SetCordsOfst.SSD1306_IMG_Column_End - BufferIMGMOV->SSD1306_SysCordsDraw->SetCordsOfst.SSD1306_IMG_Column_Str) + ColumnIndexStar);
			RowIndexStar = BufferIMGMOV->SSD1306_SysCordsDraw->SetCordsOfst.SSD1306_IMG_ROW_Str + InitialCords.SSD1306_IMG_ROW_Str;
			RowIndexEnd =  (BufferIMGMOV->SSD1306_SysCordsDraw->SetCordsOfst.SSD1306_IMG_ROW_End - BufferIMGMOV->SSD1306_SysCordsDraw->SetCordsOfst.SSD1306_IMG_ROW_Str) + RowIndexStar;
		}
		else
		{
			ColumnIndexStar = InitialCords.SSD1306_IMG_Column_Str;
			ColumnIndexEnd =  InitialCords.SSD1306_IMG_Column_End;
			RowIndexStar = InitialCords.SSD1306_IMG_ROW_Str;
			RowIndexEnd = InitialCords.SSD1306_IMG_ROW_End;
		}

		SSD1306_IMG_SetColumnIndex(ColumnIndexStar, ColumnIndexEnd);
		SSD1306_IMG_SetRowIndex(RowIndexStar,RowIndexEnd );
		SSD13_Set_ControlByte(SSD13_CNTR_BTE_DC);
		process_Stat = SSD13_Write_Buff_IMGFrames(BufferIMGMOV->SSD1306_IMGData,BufferIMGMOV->SizeBuffer);
	}

	return process_Stat;
}
