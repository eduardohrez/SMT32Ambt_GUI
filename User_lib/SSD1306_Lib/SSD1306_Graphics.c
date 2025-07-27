/*
 * SSD1306_Graphics.c
 *
 *  Created on: Jun 9, 2025
 *      Author: admin
 */


#include "SSD1306_Graphics.h"
#include "main.h"
#include "GLB_User_Defines.h"
#include "SSD1306_IMG_CNG.h"

/*Defines*/
#define SSD1306_X_Size	((uint8_t )127)
#define SSD1306_Y_Size	((uint8_t )8)
/*Variables to use*/
uint8_t SSD1306_ScreanBuffer[SSD1306_Y_Size*SSD1306_X_Size];

/*Functions */
static bool SSD1306_GrapicsGenerateLine(SSD1306_General_Cords DefinedCord, int16_t *buffer, uint8_t *sizeBuffer);
SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord);
static void SSD1306_GrapicsGenerateSystemDraw(int16_t *buffer, uint16_t Size,uint8_t SystemBuffer);
static void SSD1306_InserttoBufferScren(SSD1306_General_Cords CordsToinsert, uint8_t BufferToInsert);


/*Implemented functions*/
SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord)
{

}

void SSD1306Graph_TestFunct(void)
{
	int16_t Buffer[10];
	uint8_t Sizebuff = 5;
	SSD1306_General_Cords GenerateCords;

	GenerateCords.X_Start = 0;
	GenerateCords.X_End = 	5;
	GenerateCords.Y_Start = 0;
	GenerateCords.Y_End = 	11;

	SSD1306_GrapicsGenerateLine(GenerateCords,Buffer,&Sizebuff);
}

static bool SSD1306_GrapicsGenerateLine(SSD1306_General_Cords DefinedCord, int16_t *buffer, uint8_t *sizeBuffer)
{
	int16_t NumberStep = (DefinedCord.X_End - DefinedCord.X_Start) ;
	float Slope = PRJ_u8_ZERO;
	float Data = PRJ_u8_ZERO;
	uint32_t index;
	/*Get numbers of steps*/
	NumberStep = ((NumberStep < PRJ_u8_ZERO)? NumberStep * -1 : NumberStep);
	/*set positive steps*/
	*sizeBuffer = (NumberStep > *sizeBuffer)? *sizeBuffer:NumberStep;
	NumberStep = *sizeBuffer;

	/*Get Slope*/
	Slope = (float)(DefinedCord.Y_Start - DefinedCord.Y_End) / (float)(DefinedCord.X_Start- DefinedCord.X_End);
	/*Get the cords*/
	for (index = PRJ_u8_ZERO; index < NumberStep ; index++)
	{
		/*line formula*/
		Data = (Slope * (index - (DefinedCord.X_Start))) + DefinedCord.Y_Start ;
		/*Round values with .5 */
		buffer[index] = (Data - (int16_t)Data) >= .5 ? (int16_t)Data + 1 : (int16_t)Data;
	}

return PRJ_b_TRUE;
}

static void SSD1306_GrapicsGenerateSystemDraw(int16_t *buffer, uint16_t Size,uint8_t SystemBuffer)
{
	/*Get systems limitation cords*/
	uint16_t Limit_X = PRJ_u8_ZERO;
	uint16_t Limit_Y = PRJ_u8_ZERO;
	uint8_t SizeImgX =  (Size > Limit_X) ? Limit_X: Size; /*axis X*/
	bool allow_Limits = PRJ_b_FALSE;

	SSD1306_IMG_Get_LimitationsLCD(&Limit_X,&Limit_Y);

	/*Check max value*/
	for (index = PRJ_u8_ZERO; index < SizeImgX ; index++)
	{

	}
}
