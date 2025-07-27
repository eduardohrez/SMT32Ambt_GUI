/*
 * SSD1306_iMG_CNG.h
 *
 *  Created on: 20 jul. 2024
 *      Author: eduar
 */

#ifndef SSD1306_LIB_SSD1306_IMG_CNG_H_
#define SSD1306_LIB_SSD1306_IMG_CNG_H_

#include "SSD1306_lib.h"


/*defines the type definitions*/
typedef uint8_t	SSD1306_IMG_Select_CNF;

typedef uint8_t* SSD1306_Continuous_CMD_Buffer;

typedef struct Init_size_commands
{
	uint16_t 	SizeCMD;
	uint8_t 	CMD;
}SSD1306_IMG_Size_CMD_SEND;

/*definitions of defines */
#define SSD1306_IMG_CNF_DEFAULT		((SSD1306_IMG_Select_CNF)0x00)
#define SSD1306_IMG_CNF_USER		((SSD1306_IMG_Select_CNF)0x01)

#define SSD1306_MAX_COLUMN_INDEX	((uint8_t)127) /*X axis*/
#define SSD1306_MAX_ROW_INDEX		((uint8_t)7)	/*Number of rows*/
#define SSD1306_PIX_PER_ROW			((uint8_t)7)	/*Pix per row*/



/*Def structures*/

typedef struct Init_lcd
{
	SSD1306_CMD_Set_Multiplex_Ratio		Init_Cnf_Set_Multiplex_Ratio;
	SSD1306_CMD_Set_Display_Offset		Init_Cnf_Set_Display_Offset;
	SSD1306_CMD_Set_Display_Start_Line	Init_Cnf_Set_Display_Start_Line;
	SSD1306_CMD_Set_Segment_Re_map		Init_Cnf_Set_Segment_Re_map;
	SSD1306_CMD_Set_COM_Output_Scan_Direction	Init_Cnf_Set_COM_Output_Scan_Direction;
	SSD1306_CMD_Set_COM_Pins_Hardware_Configuration	Init_Cnf_Set_COM_Pins_Hardware_Configuration;
	SSD1306_CMD_Set_Contrast_Control	Init_Cnf_Set_Contrast_Control;
	SSD1306_CMD_Entire_Display_ON		Init_Cnf_Set_Entire_Display_ON;
	SSD1306_CMD_Set_Normal_Inverse_Display	Init_Cnf_Set_Normal_Inverse_Display;
	SSD1306_CMD_Set_Display_Clock_Divide_Ratio_Oscillator_Frequency	Init_Cnf_Set_Display_Clock_Divide;
	SSD1306_CMD_Set_Charge_Pump_Setting	Init_Cnf_Set_Charge_Pump_Setting;
	SSD1306_CMD_Set_Display_ON_OFF		Init_Cnf_Set_Display_ON;

}SSD1306_IMG_Init_LCD_CNF;


/*Configure how the pixels will be display*/
typedef struct Displ_cfgImag
{
	SSD1306_CMD_Set_Memory_Addressing_Mode									Disp_CNF_Set_Memory_Addressing_Mode;
	SSD1306_CMD_Set_Column_Address											Disp_CNF_Set_Column_Address;
	SSD1306_CMD_Set_Page_Address											Disp_CNF_Set_Page_Address;
}SSD1306_IMG_Displ_CNF_Imag_CMD;

/*Defines where need draw the image*/
typedef struct IMG_SetArea_Cords
{
		/*Start cords*/
	uint8_t	SSD1306_PixStartX;
	uint8_t	SSD1306_PixStartY;
		/*End cords*/
	uint8_t	SSD1306_PixEndX;
	uint8_t	SSD1306_PixEndY;
}SSD1306_IMG_SetArea_Cord;

/*size image by columns and Rows, Native system of LCD is by columns and cords*/
typedef struct IMG_SetArea_Syst
{
			/*Start*/
	uint8_t	SSD1306_IMG_Column_Str;
	uint8_t	SSD1306_IMG_ROW_Str;
			/*End*/
	uint8_t	SSD1306_IMG_Column_End;
	uint8_t	SSD1306_IMG_ROW_End;

}SSD1306_IMG_SetArea_Syst;






/*Used for draw the elements in a GUI*/
typedef struct GEN_Elements_GUI_Struct
{
	SSD1306_IMG_SetArea_Cord Cords_Area;
	uint8_t		Number_Element;
}SSD1306_GEN_Elements_GUI_;




extern ErrorStatus Init_SSD1306IMG_CNF(SSD1306_IMG_Select_CNF Configuration,SSD1306_IMG_Init_LCD_CNF * InputConfig);

extern void SSD1306_IMG_UserLoadCNF(SSD1306_IMG_Init_LCD_CNF SSD1306_IMG_CNF);

extern ErrorStatus SSD1306_IMG_Clear_LCD(void); /*Clear all LCD*/
extern ErrorStatus SSD1306_IMG_Fill_LCD(void);	/*Fill all LCD*/

extern void SSD1306_IMG_Get_LimitationsLCD(uint16_t *Limit_X, uint16_t *Limit_Y);

extern ErrorStatus SSD1306_IMG_Continuous_CMD_Send(SSD1306_Continuous_CMD_Buffer, uint16_t size);

extern ErrorStatus SSD1306_IMG_Configure_Disp_Image(SSD1306_IMG_Select_CNF Configuration ,SSD1306_IMG_Displ_CNF_Imag_CMD *LoadConf);

extern ErrorStatus SSD1306_IMG_SetColumnIndex(uint8_t Initial, uint8_t Final);

extern ErrorStatus SSD1306_IMG_SetRowIndex(uint8_t Initial, uint8_t Final);

extern ErrorStatus SSD1306_IMG_Write_Image(uint8_t *BufferImage, uint16_t size_Buff);

extern ErrorStatus SSD1306_IMG_Draw_IMG_BY_Syst(SSD1306_IMG_SetArea_Syst cords,uint8_t *IMG_Buffer, uint16_t SizeBuffer);

extern ErrorStatus SSD1306_IMG_Draw_IMGMOV_EADP(SSD1306_CMD_IMGStruct_Address *BufferIMGMOV,SSD1306_CMD_SetArea_Syst InitialCords); /*Draw image "EXTRACT AREA DIFERENCE PIXEL"*/

#endif /* SSD1306_LIB_SSD1306_IMG_CNG_H_ */
