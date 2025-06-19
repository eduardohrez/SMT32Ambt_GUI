/*
 * SSD1306_lib.h
 *
 *  Created on: 20 abr. 2024
 *      Author: eduar
 */

#ifndef SSD1306_LIB_SSD1306_LIB_H_
#define SSD1306_LIB_SSD1306_LIB_H_

#include "main.h"

/********** Defines commands for the library **********/
#define   Set_Contrast_Control                                    	((uint8_t)0)
#define   Entire_Display_ON                                       	((uint8_t)1)
#define   Set_Normal_Inverse_Display                              	((uint8_t)2)
#define   Set_Display_ON_OFF                                      	((uint8_t)3)
#define   Continuous_Horizontal_Scroll_Setup                      	((uint8_t)4)
#define   Continuous_Vertical_and_Horizontal_Scroll_Setup         	((uint8_t)5)
#define   Deactivate_scroll                                       	((uint8_t)6)
#define   Activate_scroll                                         	((uint8_t)7)
#define   Set_Vertical_Scroll_Area                                	((uint8_t)8)
#define   Set_Lower_Column_Start_Address_for_Page_Addressing_Mode 	((uint8_t)9)
#define   Set_Higher_Column_Start_Address_for_Page_Addressing_Mode	((uint8_t)10)
#define   Set_Memory_Addressing_Mode                              	((uint8_t)11)
#define   Set_Column_Address                                      	((uint8_t)12)
#define   Set_Page_Address                                        	((uint8_t)13)
#define   Set_Page_Start_Address_for_Page_Addressing_Mode         	((uint8_t)14)
#define   Set_Display_Start_Line                                  	((uint8_t)15)
#define   Set_Segment_Re_map                                      	((uint8_t)16)
#define   Set_Multiplex_Ratio                                     	((uint8_t)17)
#define   Set_COM_Output_Scan_Direction                           	((uint8_t)18)
#define   Set_Display_Offset                                      	((uint8_t)19)
#define   Set_COM_Pins_Hardware_Configuration                     	((uint8_t)20)
#define   Set_Display_Clock_Divide_Ratio_Oscillator_Frequency     	((uint8_t)21)
#define   Set_Pre_charge_Period                                   	((uint8_t)22)
#define   Set_VCOMH_Deselect_Level                                	((uint8_t)23)
#define   Command_for_no_operation                                	((uint8_t)24)
#define   Charge_Pump_Setting										((uint8_t)25)

/*Define for "Entire Display ON"*/
#define  Resume_RAM		 	((uint8_t)0x00)
#define  Entire_display_ON	((uint8_t)0x01)
/*Define for "Set Normal/InverseDisplay"*/
#define  Normal_display		((uint8_t)0x00) /*Reset*/
#define  Inverse_display	((uint8_t)0x01)
/*Define for "Set Display ON/OFF"*/
#define  Display_OFF		((uint8_t)0x00)
#define  Display_ON			((uint8_t)0x01)
/*Continuous Horizontal Scroll Setup*/
#define  Right_Horizontal	((uint8_t)0x00)
#define  Left_Horizontal	((uint8_t)0x01)
/*Define for  "Continuous Horizontal Scroll Setup"*/
#define  Vertical_Right_Horizontal	((uint8_t)0x01)
#define  Vertical_Left_Horizontal 	((uint8_t)0x02)

/*Define for "Set Lower Column 0x0F and Set Higher Column"*/
#define  SET_RESET			((uint8_t)0x00)
#define  L_H_Column_MASK	((uint8_t)0x0F)
/*Define for "Set Page Start"*/
#define  PAGE_MASK			((uint8_t)0x07)
/*Define for "Set Display Start Line"*/
#define  RESET_Disp_Start_Line	((uint8_t)0x00)
#define  Disp_Start_Line_MASK	((uint8_t)0x3F)
/*Define for "Set Segment Re-map"*/
#define  column_address_0	((uint8_t)0x00)
#define  column_address_127	((uint8_t)0x01)
/*Define for "Set COM Output Scan Direction"*/
#define  COM_normal_mode	((uint8_t)0x00)
#define  COM_remapped_mode	((uint8_t)0x08)

/*Max data 8 bytes for the display*/
#define  SSD1306_SIZE_DATA_BYTES	((uint16_t)1024 ) /* 128 x 8 */

/*Control Byte mask*/
#define SSD13_CNTR_BTE_CO				((uint8_t)0x80)	/*If the Co bit is set as logic “0”, the transmission of the following information will contain data bytes only*/
#define SSD13_CNTR_BTE_DC				((uint8_t)0x40)	/*The D/C# bit determines the next data byte is acted as a command or a data. If the D/C# bit is set to logic “0”, it defines the following data byte as a command. If the D/C# bit is set to logic “1”*/
#define SSD13_CNTR_BTE_CLEAR			((uint8_t)0x00)


/*Structures declaration*/
typedef struct CMD0
{
	uint8_t Contrast_Control;

}SSD1306_CMD_Set_Contrast_Control;

typedef struct CMD1
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Entire_Display_ON;

typedef struct CMD2
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_Normal_Inverse_Display;

typedef struct CMD3
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_Display_ON_OFF;


typedef struct CMD4
{
	uint8_t Set_Mask; /*Value mask for the command*/
	uint8_t DUMMY_A; /*value 0x00*/
	uint8_t	Start_Page_address;
	uint8_t	Frames_Frequency;
	uint8_t	End_Page_Address;
	uint8_t DUMMY_E; /*value 0x00*/
	uint8_t DUMMY_F; /*value 0xFF*/

}SSD1306_CMD_Continuous_Horizontal_Scroll_Setup;


typedef struct CMD5
{
	uint8_t Set_Mask; /*Value mask for the command*/
	uint8_t DUMMY_A; /*value 0x00*/
	uint8_t	Start_Page_address;
	uint8_t	Frames_Frequency;
	uint8_t	End_Page_Address;
	uint8_t	Vertical_Sroll_offset;

}SSD1306_CMD_Continuous_Vertical_and_Horizontal_Scroll_Setup;


/*Deactivate_scroll, is only one value*/
/*Activate_scroll, is only one value*/

typedef struct CMD8
{
	uint8_t	Num_Rows_Top;
	uint8_t	Num_Rows_scroll_Area;

}SSD1306_CMD_Set_Vertical_Scroll_Area;

/*Todo test this */
typedef struct CMD9
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_Lower_Column_Start_Address_for_Page_Addressing_Mode;

typedef struct CMD10
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_Higher_Column_Start_Address_for_Page_Addressing_Mode;

typedef struct CMD11
{
	uint8_t	Addressing_Mode;

}SSD1306_CMD_Set_Memory_Addressing_Mode;

typedef struct CMD12
{
	uint8_t	Column_start_Address_Range;
	uint8_t	Column_end_Address_Range;

}SSD1306_CMD_Set_Column_Address;

typedef struct CMD13
{
	uint8_t	Page_start_Address_Range;
	uint8_t	Page_end_Address_Range;

}SSD1306_CMD_Set_Page_Address;

typedef struct CMD14
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_Page_Start_Address_for_Page_Addressing_Mode;

typedef struct CMD15
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_Display_Start_Line;

typedef struct CMD16
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_Segment_Re_map;


typedef struct CMD17
{
	uint8_t MUX_ratio;

}SSD1306_CMD_Set_Multiplex_Ratio;

typedef struct CMD18
{
	uint8_t Set_Mask; /*Value mask for the command*/

}SSD1306_CMD_Set_COM_Output_Scan_Direction;

typedef struct CMD19
{
	uint8_t Vertical_shift_COM;

}SSD1306_CMD_Set_Display_Offset;

typedef struct CMD20
{
	uint8_t Hardware_Config;

}SSD1306_CMD_Set_COM_Pins_Hardware_Configuration;

typedef struct CMD21
{
	uint8_t Divide_Ratio_OSC_Freq;

}SSD1306_CMD_Set_Display_Clock_Divide_Ratio_Oscillator_Frequency;


typedef struct CMD22
{
	uint8_t Phase1_Phase2;

}SSD1306_CMD_Set_Pre_charge_Period;


typedef struct CMD23
{
	uint8_t VCOMH_Deselect;

}SSD1306_CMD_Set_VCOMH_Deselect_Level;

/* Command_for_no_operation 24 */

typedef struct CMD25
{
	uint8_t Set_Charge_Pump_Setting;

}SSD1306_CMD_Set_Charge_Pump_Setting;


/*--------------------------------Structure for write in the LCD reduce use of memory--------------------------------*/

/*size image by columns and Rows, Native system of LCD is by columns and cords*/
typedef struct IMG_SetArea_System
{
			/*Start*/
	uint8_t	SSD1306_IMG_Column_Str;
	uint8_t	SSD1306_IMG_ROW_Str;
			/*End*/
	uint8_t	SSD1306_IMG_Column_End;
	uint8_t	SSD1306_IMG_ROW_End;

}SSD1306_CMD_SetArea_Syst;

typedef struct IMG_SetArea_SystemOfst
{
	SSD1306_CMD_SetArea_Syst SetCordsOfst;
	uint8_t ApplyOfset;


}SSD1306_CMD_SetArea_SystOfst;

/*Define Structure for image*/
typedef struct IMG_ImageLoad
{
	uint8_t SSD1306_Value;
	uint8_t SSD1306_TimesWrite;
}SSD1306_CMD_ImageLoad;

/*Use structure for draw Image*/
typedef struct Draw_IMGStruct
{
	SSD1306_CMD_SetArea_SystOfst	*SSD1306_SysCordsDraw;
	SSD1306_CMD_ImageLoad			*SSD1306_IMGData;
	uint16_t						SizeBuffer;

}SSD1306_CMD_IMGStruct_Address;


/*Address Lib*/
#define	SSD1306_ADDR												((uint8_t)0x78)
#define	SSD1306_ADDR_W												((uint16_t)(SSD1306_ADDR|0x00))
#define	SSD1306_ADDR_R												((uint16_t)(SSD1306_ADDR|0x01))

/*Functions */
/*Initialize function for SSD13 library*/
extern void SSD13_Init(void);
/*Execute cyclic task for process SSD13*/
extern void SSD13_Cyclic_10ms(void);

extern uint16_t SSD13_Generate_Size_Continus_CMD(uint16_t size);


/*Request command*/
extern ErrorStatus SSD13_Set_ControlByte(uint8_t ControlByte);

extern ErrorStatus SSD13_Request_CMD_Struct( void *Command_Struct ,uint8_t Command_Select);
extern ErrorStatus SSD13_Write_BufferSelect(uint8_t *BufferPoint, uint16_t size);
extern ErrorStatus SSD13_Write_ValueTimes(uint8_t value, uint16_t Times);
/*used for GIFS or images with movement*/
extern ErrorStatus SSD13_Write_Buff_IMGFrames(SSD1306_CMD_ImageLoad BufferFrames[], uint16_t SizeBuffer);

//extern ErrorStatus SSD13_Continus_CMD_Request(uint8_t *BufferPoint, uint16_t size);

extern ErrorStatus SSD13_Set_Control_Byte(uint8_t Control_Byte);


/*Test SSD1306*/
extern void SSD13_TestLib(void);



#endif /* SSD1306_LIB_SSD1306_LIB_H_ */
