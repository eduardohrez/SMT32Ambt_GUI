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
/*Define structures*/

typedef struct
{
	SSD1306_General_Cords CordsGraph;
	uint16_t 	SizeBuffer;
	uint8_t RowSize;
	uint8_t MaxValueY;
	uint8_t MaxValueX;


}GrapicInf;


/*Variables to use*/
uint8_t SSD1306_ScreanBuffer[SSD1306_Y_Size*SSD1306_X_Size];

/*Functions */
static bool SSD1306_GrapicsGenerateLine(SSD1306_General_Cords DefinedCord, int16_t *buffer, uint8_t *sizeBuffer);
SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord);
static void SSD1306_GrapicsGenerateSystemDraw(int16_t *bufferIn, GrapicInf InfoGraph,uint8_t *bufferOut);
static void SSD1306_InserttoBufferScren(SSD1306_General_Cords CordsToinsert, uint8_t BufferToInsert);
/*Calculate buffer for system cords*/
static uint32_t SSD1306_GetSizeBufferSystem(uint16_t X_MaxCords,uint16_t Y_MaxCords, uint8_t *RowsSize);

/*Implemented functions*/
SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord)
{

}

void SSD1306Graph_TestFunct(void)
{
	int16_t Buffer[10];
	uint8_t Sizebuff = 5;
	uint8_t SystemBuffer[12];
	uint8_t index;
	SSD1306_General_Cords GenerateCords;
	GrapicInf GraphInfo;

	for (index = PRJ_u8_ZERO; index < GLB_Usr_Array_Size_uint8(SystemBuffer); ++index)
	{
		SystemBuffer[index] = PRJ_u8_ZERO;
	}

	GenerateCords.X_Start = 0;
	GenerateCords.X_End = 	5;
	GenerateCords.Y_Start = 0;
	GenerateCords.Y_End = 	11;

	GraphInfo.CordsGraph = GenerateCords;
	GraphInfo.MaxValueX  = GenerateCords.X_End;
	GraphInfo.MaxValueY  = GenerateCords.Y_End;
	GraphInfo.SizeBuffer = SSD1306_GetSizeBufferSystem(GenerateCords.X_End, GenerateCords.Y_End, &GraphInfo.RowSize);

	/*Test graphics */
	SSD1306_GrapicsGenerateLine(GenerateCords,Buffer,&Sizebuff);
	SSD1306_GrapicsGenerateSystemDraw(Buffer,GraphInfo,SystemBuffer);
}


/*Get size buffer Systems cords*/
static uint32_t SSD1306_GetSizeBufferSystem(uint16_t X_MaxCords,uint16_t Y_MaxCords, uint8_t *RowsSize)
{
	uint32_t SizeBuffer = PRJ_u8_ZERO;
	uint8_t RowsAvailable = Y_MaxCords/(SSD1306_PIX_PER_ROW + 1);

	RowsAvailable = ((Y_MaxCords + 1)%8 > 0) ? RowsAvailable +1 : RowsAvailable;
	*RowsSize = RowsAvailable;
	SizeBuffer = RowsAvailable * X_MaxCords;

	return SizeBuffer;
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


/*Transform the cords to data for a buffer*/
static void SSD1306_GrapicsGenerateSystemDraw(int16_t *bufferIn, GrapicInf InfoGraph,uint8_t *bufferOut)
{
	/*Get systems limitation cords*/
	uint16_t Limit_X = SSD1306_MAX_COLUMN_INDEX;
	uint16_t Limit_Y = (SSD1306_PIX_PER_ROW + 1) * (SSD1306_MAX_ROW_INDEX + 1);
	uint8_t SizeImgX =  (InfoGraph.CordsGraph.X_End > Limit_X) ? Limit_X: InfoGraph.CordsGraph.X_End; /*axis X*/
	uint16_t index;
	bool allow_Limits = PRJ_b_FALSE;
	uint16_t IndexBuffOut = PRJ_u8_ZERO;


	SSD1306_IMG_Get_LimitationsLCD(&Limit_X,&Limit_Y);

	/*Check max value*/
	for (index = PRJ_u8_ZERO; index < SizeImgX ; index++)
	{
		/*Generate the which can be store the pixel*/
		IndexBuffOut = ((bufferIn[index]/(SSD1306_PIX_PER_ROW + 1))*InfoGraph.MaxValueX); /*Check the position buffer*/

		bufferOut[IndexBuffOut] |=  PRJ_u8_ONE << (bufferIn[IndexBuffOut] % (SSD1306_PIX_PER_ROW + 1)); /*Set value on the buffer*/
	}
}
