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
static bool SSD1306_GrapicsGenerateLine(SSD1306_General_Cords DefinedCord);
SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord);
static void SSD1306_InserttoBufferScren(SSD1306_General_Cords CordsToinsert, uint8_t BufferToInsert);


/*Implemented functions*/
SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord)
{

}

extern void SSD1306_TestFunct(void)
{
	SSD1306_General_Cords GenerateCords;

	GenerateCords.X_End = 5;
	GenerateCords.X_Start = 0;
	GenerateCords.Y_Start = 0;
	GenerateCords.Y_Start = 5;

	SSD1306_GrapicsGenerateLine(GenerateCords);
}

static bool SSD1306_GrapicsGenerateLine(SSD1306_General_Cords DefinedCord)
{
	int16_t NumberStep = (DefinedCord.Y_End - DefinedCord.Y_Start) ;
	int32_t Slope = PRJ_u8_ZERO;
	int16_t Y_Resukts = PRJ_u8_ZERO;
	uint8_t axis_X;

	NumberStep = ((NumberStep < PRJ_u8_ZERO)? NumberStep * -1 : NumberStep);

	Slope = (DefinedCord.Y_Start - DefinedCord.Y_End) / (DefinedCord.X_Start- DefinedCord.X_End);

	Y_Resukts = (Slope * (axis_X - (DefinedCord.X_Start))) - DefinedCord.Y_End ; /*TODO check this*/

return PRJ_b_TRUE;
}
