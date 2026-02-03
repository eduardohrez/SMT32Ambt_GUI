/*
 * amb_mon_gui.c
 *
 *  Created on: Nov 18, 2024
 *      Author: eduar
 */


#include "amb_mon_gui.h"
#include "main.h"
#include "SSD1306_IMG_CNG.h"
#include "Font_store.h"
#include "GLB_User_Defines.h"
#include "DS3231_comm.h"

#define AMBT_MONT_MAX_DIG		((uint8_t)4)
#define AMBT_MONT_TIME_DIG		((uint8_t)6)

/*Measure time*/
#define AMBT_MONT_TIME_MEAS 	((uint8_t)50)
#define AMBT_MONT_PRESS_DIGT	((uint8_t)5)
#define AMBT_MONT_MAX_DIGITS	((uint8_t)10)

/*--------------Enum defs--------------*/
typedef enum Disp_Type
{
	Temp = 0,
	Press,
	Humed,
	Hour
}SSD1306_IMG_Disp_Type;

typedef enum Disp_Type_Process
{
	Image = 0,
	Digits,

}SSD1306_IMG_Disp_Data;

/*--------------Type defs--------------*/
/*Define layer, for multiples digits*/
typedef struct SSD1306_IMG_SetArea_4_Digits
{
	SSD1306_IMG_SetArea_Syst Digit1;
	SSD1306_IMG_SetArea_Syst Digit2;
	SSD1306_IMG_SetArea_Syst Digit3;
	SSD1306_IMG_SetArea_Syst Digit4;

}SSD1306_IMG_SetArea_4_Dig;

typedef struct Pointer_DigitsDraw
{
	const SSD1306_IMG_SetArea_Syst *Address_ImgDraw;
	const uint8_t SizeDigits_Draw;
	const uint8_t EnableDot;
	const SSD1306_IMG_SetArea_Syst *cordsDot;
}SSD1306_IMG_Addr_Digits_Type1;

#if SingleDigits == 1
/*Digits to write in all display*/
const static SSD1306_IMG_SetArea_Syst AMBT_MONT_DefineLeyout_Digits_AllDysp[] =
{
		{93,0,124,6},/*Digit right to left*/
		{62,0,93,6},
		{31,0,62,6},
		{0,0,31,6}
};
#endif
/*Digits to write in all display*/
const static SSD1306_IMG_SetArea_Syst AMBT_MONT_DefineLeyout_Digits_AllDysp[] =
{
		{70,0,79,1},
		{60,0,69,1},
		{50,0,59,1},
		{40,0,49,1}
};
/*Digits to write in 4 lines*/
const static SSD1306_IMG_SetArea_4_Dig AMBT_MONT_Define_4_Lines[] =
{
		/*Layer 1*/
		{
				{70,0,80,2},
				{60,0,70,2},
				{50,0,60,2},
				{40,0,50,2}
		},
		{
				{70,2,80,4},
				{60,2,70,4},
				{50,2,60,4},
				{40,2,50,4}
		},
		{
				{70,4,80,6},
				{60,4,70,6},
				{50,4,60,6},
				{40,4,50,6}
		}
};

/*Digits to write 3 data*/
const static SSD1306_IMG_SetArea_4_Dig AMBT_MONT_Define_4_Lines_3_Lay[] =
{
		/*Layer 1 use 3 lines*/
		{
				{80,2,94,4},
				{65,2,79,4},/*Space for Dot*/
				{46,2,60,4},
				{31,2,45,4}
		},
		/*Layer 2 use 2 lines*/
		{
				{70,3,80,5},
				{60,3,70,5},
				{50,3,60,5},
				{40,3,50,5}
		},
		/*Layer 3 use 2 lines*/
		{
				{70,5,80,7},
				{60,5,70,7},
				{50,5,60,7},
				{40,5,50,7}
		}
};

const static SSD1306_IMG_SetArea_Syst AMBT_MONT_Define_5_Digts_2_Show[] =
{
		{80,5,89,7},
		{70,5,79,7},
		{60,5,69,7},
		{50,5,59,7},
		{40,5,49,7}
};
/*Use for time*/
const static SSD1306_IMG_SetArea_Syst AMBT_MONT_Define_6_Digts_2_Show[] =
{
		{82,0,91,2},
		{72,0,81,2},
		{59,0,68,2},
		{49,0,58,2},
		{36,0,45,2},
		{26,0,35,2}
};



const static SSD1306_CMD_SetArea_Syst Gif_Temp_Pos[] =
{
		{32,0,95,8},

};
const static SSD1306_IMG_SetArea_Syst AMBT_Dot_Temp[] =
{
		{61,4,65,4},


};

const static SSD1306_IMG_SetArea_Syst AMBT_Dot_Hour[] =
{
		/*Top dots*/
		{45,0,48,0},
		{68,0,71,0},
		{45,1,48,1},
		{68,1,71,1},

};


/*Define tables*/
const static SSD1306_IMG_Addr_Digits_Type1 SSD1306_IMG_Amb_Draw_Type1[] =
{
		{(SSD1306_IMG_SetArea_Syst*)&AMBT_MONT_Define_4_Lines_3_Lay[0], AMBT_MONT_MAX_DIG, 		PRJ_b_TRUE,	&AMBT_Dot_Temp[0]},
		{(SSD1306_IMG_SetArea_Syst*)&AMBT_MONT_Define_5_Digts_2_Show, 	GLB_Usr_Array_Size_uint8(AMBT_MONT_Define_5_Digts_2_Show),	PRJ_b_FALSE,NULL},
		{(SSD1306_IMG_SetArea_Syst*)&AMBT_MONT_Define_4_Lines_3_Lay[2],	AMBT_MONT_MAX_DIG,		PRJ_b_FALSE,NULL },
		{(SSD1306_IMG_SetArea_Syst*)&AMBT_MONT_Define_6_Digts_2_Show[0],AMBT_MONT_TIME_DIG,		PRJ_b_TRUE,&AMBT_Dot_Hour[0] }

};


uint32_t AMB_MONT_Curr_Temp;
uint32_t AMB_MONT_Curr_Hum;
uint32_t AMB_MONT_Curr_Press;
uint32_t AMB_MONT_Curr_Time;

uint32_t AMB_MONT_Max_Temp;
uint32_t AMB_MONT_Max_Hum;
uint32_t AMB_MONT_Max_Press;

uint8_t AMB_MONT_Temp_Last_Digits[AMBT_MONT_MAX_DIG];  /*Temperature*/
uint8_t AMB_MONT_Press_Last_Digits[AMBT_MONT_MAX_DIG]; /*pressure*/
uint8_t AMB_MONT_Humm_Last_Digits[AMBT_MONT_MAX_DIG];  /*humedity*/
uint8_t AMB_MONT_Time_Last_Digits[AMBT_MONT_TIME_DIG];  /*Time*/

/*Check the dot to write */
bool AMB_MONT_DotCheck[GLB_Usr_Array_Size_uint8(SSD1306_IMG_Amb_Draw_Type1)];
/*Counter measure*/
uint16_t AMB_MONT_Meas_Time;
/*Use the counter for each process*/
uint32_t AMB_MONT_Counter_Time;
/*counter for each process*/
uint32_t AMB_MONT_Process_Disp_Data;
/*Process the display data*/
SSD1306_IMG_Disp_Data AMB_MONT_State_Display;

static void Get_Measure(void);

static void Get_DigitsBuffer(uint32_t Number,uint8_t Buffer[],SSD1306_IMG_Disp_Type Type_Data);

static void Draw_All_Data(SSD1306_IMG_Disp_Type Type_Disp,const SSD1306_IMG_Addr_Digits_Type1 *WRdigits, uint8_t *Buffer); /*Show T, P, H*/

static void Process_Show_Hour(void); /*Process to Show the Hour, digits and image*/


extern void AMB_MONT_GUI_Init(void)
{
	uint8_t index;
	AMB_MONT_Curr_Temp = (uint32_t)PRJ_u8_ZERO;
	AMB_MONT_Curr_Hum =  (uint32_t)PRJ_u8_ZERO;
	AMB_MONT_Max_Temp =  (uint32_t)PRJ_u8_ZERO;
	AMB_MONT_Max_Hum =   (uint32_t)PRJ_u8_ZERO;
	AMB_MONT_Meas_Time = (uint16_t)PRJ_u8_ZERO;

	AMB_MONT_Counter_Time =	(uint32_t)PRJ_u8_ZERO;
	AMB_MONT_Process_Disp_Data =(uint32_t)PRJ_u8_ZERO;
	AMB_MONT_State_Display = Image;

	for (index = PRJ_u8_ZERO; index < AMBT_MONT_MAX_DIG; index++)
	{
		AMB_MONT_Temp_Last_Digits[index] = PRJ_u8_ONES;
		AMB_MONT_Press_Last_Digits[index] = PRJ_u8_ONES;
		AMB_MONT_Humm_Last_Digits[index] = PRJ_u8_ONES;
		AMB_MONT_Time_Last_Digits[index] = PRJ_u8_ONES;
	}
	for (index = PRJ_u8_ZERO; index < GLB_Usr_Array_Size_uint8(AMB_MONT_Time_Last_Digits); index++)
	{

		AMB_MONT_Time_Last_Digits[index] = PRJ_u8_ONES;
	}

	for (index = PRJ_u8_ZERO; index < GLB_Usr_Array_Size_uint8(SSD1306_IMG_Amb_Draw_Type1); index++)
	{
		AMB_MONT_DotCheck[index] = PRJ_b_FALSE;
	}
}

static void Get_DigitsBuffer(uint32_t Number,uint8_t Buffer[],SSD1306_IMG_Disp_Type Type_Data)
{
	uint8_t index;
	uint8_t Digits = SSD1306_IMG_Amb_Draw_Type1[Type_Data].SizeDigits_Draw;

	for (index = PRJ_u8_ZERO; index < Digits; index++)
		{
			Buffer[index] = Number%10;
			Number = Number / 10;
		}

}


/*Run cyclically*/
extern void AMB_MONT_GUI_Cycl(void)
{
	uint8_t Current_Digits[10];

	if(AMB_MONT_Meas_Time >= AMBT_MONT_TIME_MEAS)
	{
		AMB_MONT_Meas_Time = 0;
		AMB_MONT_Curr_Temp = BMP280_Read_Temperature();
		AMB_MONT_Curr_Press = BMP280_Read_pression();
		/*get time*/
		AMB_MONT_Curr_Time = DS3231_ReadTimeSigleValue(PRJ_b_FALSE);

		/*Check the max measure*/
		if(AMB_MONT_Curr_Temp > AMB_MONT_Max_Temp)
		{
			AMB_MONT_Max_Temp = AMB_MONT_Curr_Temp;
		}
		else
		{
			/*No necessary do something*/
		}

		if(AMB_MONT_Curr_Press > AMB_MONT_Max_Press)
		{
			AMB_MONT_Max_Press = AMB_MONT_Curr_Press;
		}
		else
		{
			/*No necessary do something*/
		}
	}

#if SingleDigits == 1
	for (index = PRJ_u8_ZERO; index < AMBT_MONT_MAX_DIG; index++)
	{
		/*Check if is diferent to update*/
		if(AMB_MONT_Temp_Last_Digits[index] != Current_Digits[index] )
		{
			SSD1306_IMG_Draw_IMG_BY_Syst(AMBT_MONT_DefineLeyout_Digits_AllDysp[index],FONT_STRUCT_Digit_Def[Current_Digits[index]].DgitBuffer, FONT_STRUCT_Digit_Def[Current_Digits[index]].SizeDig);
			AMB_MONT_Temp_Last_Digits[index] = Current_Digits[index];
		}
		else
		{
			/*No necessary update*/
		}
	}
#endif

	/*Display measure*/
	/*Display Hour*/
	Get_DigitsBuffer(AMB_MONT_Curr_Time, Current_Digits, Hour);
	Draw_All_Data(Hour,&SSD1306_IMG_Amb_Draw_Type1[Hour],&Current_Digits[0]);

	Get_DigitsBuffer(AMB_MONT_Curr_Temp, Current_Digits, Temp);
	Draw_All_Data(Temp,&SSD1306_IMG_Amb_Draw_Type1[Temp],&Current_Digits[0]);

	Get_DigitsBuffer(AMB_MONT_Curr_Press, Current_Digits, Press);

	Draw_All_Data(Press,&SSD1306_IMG_Amb_Draw_Type1[Press],&Current_Digits[0]);


//	if(AMB_MONT_Process_Disp_Data < 32)
//	{
//		Process_Show_Hour();
//		AMB_MONT_Process_Disp_Data++;
//
//	}

	AMB_MONT_Meas_Time++;

	}




static void Draw_All_Data(SSD1306_IMG_Disp_Type Type_Disp,const SSD1306_IMG_Addr_Digits_Type1 *WRdigits, uint8_t *Buffer)
{
	uint8_t index;
	SSD1306_IMG_SetArea_Syst *Firts_Digit = NULL;
	uint8_t Num_Digits;
	uint8_t *Compare_Digits = NULL;
	FONT_STRUCT_Digit *DigitsFontPointer = NULL;
	if( (Buffer != NULL) && (WRdigits != NULL))
	{
		Firts_Digit = WRdigits->Address_ImgDraw;
		Num_Digits = WRdigits->SizeDigits_Draw;
		switch (Type_Disp)
		{
		case Temp:
			/*Check if is necessary the dot*/
			if( (PRJ_b_TRUE  == WRdigits->EnableDot) && (!AMB_MONT_DotCheck[Temp]) )
			{
				SSD1306_IMG_Draw_IMG_BY_Syst(*WRdigits->cordsDot,Dot_UsedType1Temp,GLB_Usr_Array_Size_uint16(Dot_UsedType1Temp) );
				AMB_MONT_DotCheck[Temp] = PRJ_b_TRUE;
			}
			Compare_Digits = AMB_MONT_Temp_Last_Digits;
			DigitsFontPointer = FONT_STRUCT_3_Lay_Digit_Def;
			break;
		case Humed:
			Compare_Digits = AMB_MONT_Humm_Last_Digits;
			DigitsFontPointer = FONT_STRUCT_Digit_Def;
			break;
		case Press:
			Compare_Digits = AMB_MONT_Press_Last_Digits;
			DigitsFontPointer = FONT_STRUCT_Digit_Def;
			break;
		case Hour:
			/*Check if is necessary the dot*/
			if( (PRJ_b_TRUE  == WRdigits->EnableDot) && (!AMB_MONT_DotCheck[Hour]) )
			{
				SSD1306_IMG_Draw_IMG_BY_Syst(*WRdigits->cordsDot,DoubleDot_UsedType1Hour,GLB_Usr_Array_Size_uint16(DoubleDot_UsedType1Hour) );
				SSD1306_IMG_Draw_IMG_BY_Syst(*((WRdigits->cordsDot) +1),DoubleDot_UsedType1Hour,GLB_Usr_Array_Size_uint16(DoubleDot_UsedType1Hour) );
				/*Boton part two dots*/
				SSD1306_IMG_Draw_IMG_BY_Syst(*((WRdigits->cordsDot) +2),DoubleDot_UsedType1Hour,GLB_Usr_Array_Size_uint16(DoubleDot2_UsedType1Hour) );
				SSD1306_IMG_Draw_IMG_BY_Syst(*((WRdigits->cordsDot) +3),DoubleDot_UsedType1Hour,GLB_Usr_Array_Size_uint16(DoubleDot2_UsedType1Hour) );

				AMB_MONT_DotCheck[Hour] = PRJ_b_TRUE;
			}
			Compare_Digits = AMB_MONT_Time_Last_Digits;
			DigitsFontPointer = FONT_STRUCT_Digit_Def;

			break;
		default:
			break;
		}
		for (index = PRJ_u8_ZERO; index < Num_Digits; index++)
		{
			if( (Compare_Digits[index] != *Buffer) && (*Buffer < AMBT_MONT_MAX_DIGITS) )
			{
				SSD1306_IMG_Draw_IMG_BY_Syst(*Firts_Digit,DigitsFontPointer[*Buffer].DgitBuffer, DigitsFontPointer[*Buffer].SizeDig);
				Compare_Digits[index] = *Buffer;
			}
			Firts_Digit++;
			Buffer++;
		}
	}
}

static void Process_Show_Hour(void)
{
	switch (AMB_MONT_State_Display) {
		case Image:
			/*Draw the image*/
			//SSD1306_IMG_Draw_IMG_BY_Syst(Gif_Temp_Pos[0],GIF_Frames_Hour[AMB_MONT_Counter_Time].DgitBuffer, GIF_Frames_Hour[AMB_MONT_Counter_Time].SizeDig);
			SSD1306_IMG_Draw_IMGMOV_EADP(&Number_IMG_TEMP_Ofst[AMB_MONT_Counter_Time],Gif_Temp_Pos[0]);
			AMB_MONT_Counter_Time++;
			if(AMB_MONT_Counter_Time >= GLB_Usr_Array_Size_uint32(Number_IMG_TEMP_Ofst))
			{
				AMB_MONT_State_Display = Digits;
			}
			break;

		case Digits:
				/*Show the current data*/
			AMB_MONT_Counter_Time++;
				/*Max and minimum value*/
			break;
		default:
			break;
	}
}

