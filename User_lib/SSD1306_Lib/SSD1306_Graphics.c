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

#define SSD1306_PARTS_CIRCLE	((uint8_t )4)
#define SSD1306_3_PART_CIRCLE	((uint8_t )2)
#define SSD1306_4_PART_CIRCLE	((uint8_t )3)

/*Defines for test code*/
#define SSD1306_TestLine 0


/*Define structures*/

typedef struct
{
	SSD1306_General_Cords CordsGraph;
	uint16_t 	SizeBuffer;
	uint8_t RowSize;
	uint8_t MaxValueY;
	uint8_t MaxValueX;
}GrapicInf;


typedef struct
{
	uint8_t Column;

	uint8_t RowNum;
	uint8_t RowPix;

}SSD1306_CartToSysCords;

typedef struct
{
	uint8_t Row;
	uint8_t Column;
	uint8_t Length;
}SSD1306_GRP_SysLayer;


/*TODO change a magic numbers*/

typedef struct
{
	SSD1306_GRP_SysLayer SysCords[16];
	uint8_t BufferDraw[16];
	uint8_t OccurrenceCount;
}SSD1306_GRPToSysDraw;

typedef struct
{
	TypeGrphic GrphBuild;
	SSD1306_GRPToSysDraw ScreanBuffer[SSD1306_Y_Size];
	SSD1306_IMG_SetArea_Syst CordsSys;
}SSD1306_2D_ToSysDraw;


/*Variables to use*/
SSD1306_2D_ToSysDraw SSD1306_ScreanBuffer;

/*-------------------------Functions-------------------------*/

/*Transform cords*/
static SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord,SSD1306_General_GraphXY *Buffer2d, uint16_t Size);
static SSD1306_CartToSysCords SSD1306_GetSystemCords(SSD1306_General_GraphXY CartCords);
static SSD1306_PrepareSyscords(SSD1306_General_Cords DefinedCord);
static void SSD1306_GRPToSysDrawFill(SSD1306_CartToSysCords CordsFill);
static SSD1306_AddTobufferSysCords(SSD1306_General_Cords DefinedCord,SSD1306_General_GraphXY *Buffer2d);

static void SSD1306_GrapicsGenerateSystemDraw(int16_t *bufferIn, GrapicInf InfoGraph,uint8_t *bufferOut);
static void SSD1306_InserttoBufferScren(SSD1306_General_Cords CordsToinsert, uint8_t BufferToInsert);

static void SSD1306_SendToScreen(void);

/*functions to made the graphics */
static float Q_rsqrt(float number); /*Quake function to get square root*/
static uint16_t SSD1306_RoundValue(float RoundValue);

/*-------Generate Graphics-------*/
/*Line*/
static bool SSD1306_GrapicsGenerateLine(SSD1306_General_Cords DefinedCord, int16_t *buffer, uint8_t *sizeBuffer);
/*Circle*/
static bool SSD1306_GrapicsGenerateCircle(const SSD1306_General_Cords DefinedCord, SSD1306_General_GraphXY buffer[], uint8_t *sizeBuffer);

/*-------End graphic functions-------*/
/*Calculate buffer for system cords*/
static uint32_t SSD1306_GetSizeBufferSystem(uint16_t X_MaxCords,uint16_t Y_MaxCords, uint8_t *RowsSize);

/*-------------------------------------Implemented functions-------------------------------------*/

void SSD1306Graph_Init(void)
{
	uint16_t IndexClear;
	for (IndexClear = PRJ_u8_ZERO; IndexClear < sizeof(SSD1306_ScreanBuffer); IndexClear++)
	{
		((uint8_t*)(&SSD1306_ScreanBuffer))[IndexClear] = PRJ_u8_ZERO;
	}
}


SSD1306_IMG_SetArea_Syst SSD1306_TransformCordsToSystemCords(SSD1306_General_Cords DefinedCord,SSD1306_General_GraphXY *Buffer2d, uint16_t Size)
{
	SSD1306_IMG_SetArea_Syst RetSysCords;
	SSD1306_CartToSysCords CordsToGenerateSyscords;
	SSD1306_General_GraphXY CartesianCords;
	uint16_t Index;

	if(Buffer2d != NULL)
	{
		switch (DefinedCord.TypeGraph) {
			case Circle:

				/*Verify the match with radius and size of buffer*/
				if( (DefinedCord.Radius * SSD1306_PARTS_CIRCLE) == Size)
				{
					/*GetNumerLayers for start*/
					CartesianCords.X_Cord = DefinedCord.Radius + DefinedCord.X_Start;
					CartesianCords.Y_Cord = DefinedCord.Y_Start - DefinedCord.Radius;
					CordsToGenerateSyscords = SSD1306_GetSystemCords(CartesianCords);

					RetSysCords.SSD1306_IMG_Column_Str = CordsToGenerateSyscords.Column;
					RetSysCords.SSD1306_IMG_ROW_Str = SSD1306_GRPH_SYSGRPH_SIZEY - (CordsToGenerateSyscords.RowNum + (CordsToGenerateSyscords.RowPix > PRJ_u8_ZERO ? PRJ_u8_ONE :PRJ_u8_ZERO ));
					/*End Sys cords*/
					CartesianCords.X_Cord = DefinedCord.Radius - DefinedCord.X_Start;
					CartesianCords.Y_Cord = DefinedCord.Y_Start - DefinedCord.Radius;
					CordsToGenerateSyscords = SSD1306_GetSystemCords(CartesianCords);

					RetSysCords.SSD1306_IMG_Column_End = CordsToGenerateSyscords.Column;
					RetSysCords.SSD1306_IMG_ROW_End = SSD1306_GRPH_SYSGRPH_SIZEY - (CordsToGenerateSyscords.RowNum + (CordsToGenerateSyscords.RowPix > PRJ_u8_ZERO ? PRJ_u8_ONE :PRJ_u8_ZERO ));

					SSD1306_ScreanBuffer.CordsSys = RetSysCords;
					SSD1306_ScreanBuffer.GrphBuild = DefinedCord.TypeGraph;
					/*Get systems cords*/
					/*Todo check for rotations or orientations cords*/
					for (Index = PRJ_u8_ZERO; Index < Size; Index++)
					{
						CordsToGenerateSyscords = SSD1306_GetSystemCords(Buffer2d[Index]);
						SSD1306_GRPToSysDrawFill(CordsToGenerateSyscords);
					}
					SSD1306_SendToScreen();

				}

				break;
			default:
				break;
		}
	}

	return RetSysCords;
}


static void SSD1306_GRPToSysDrawFill(SSD1306_CartToSysCords CordsFill)
{
	uint16_t RowCalculate = PRJ_u8_ZERO;
	uint8_t bufferCalculate = PRJ_u8_ZERO;
	uint8_t GetcurrentNumber = PRJ_u8_ZERO;

	if(CordsFill.RowNum >= PRJ_u8_ONE)
	{
		RowCalculate = (CordsFill.RowNum - (CordsFill.RowPix > PRJ_u8_ZERO ? PRJ_u8_ONE : PRJ_u8_ZERO ));
	}

	if(GetcurrentNumber < GLB_Usr_Array_Size_uint8(SSD1306_ScreanBuffer.ScreanBuffer[RowCalculate].BufferDraw))
	{
		bufferCalculate = PRJ_u8_ONE << CordsFill.RowPix; /*Size of Line*/
		GetcurrentNumber = SSD1306_ScreanBuffer.ScreanBuffer[RowCalculate].OccurrenceCount;

		SSD1306_ScreanBuffer.ScreanBuffer[RowCalculate].BufferDraw[GetcurrentNumber] = bufferCalculate;

		SSD1306_ScreanBuffer.ScreanBuffer[RowCalculate].SysCords[GetcurrentNumber].Column = CordsFill.Column;
		SSD1306_ScreanBuffer.ScreanBuffer[RowCalculate].SysCords[GetcurrentNumber].Length = PRJ_u8_ONE; /*Todo: Next update check to use the length to improve the draw and to use less memory*/
		SSD1306_ScreanBuffer.ScreanBuffer[RowCalculate].SysCords[GetcurrentNumber].Row = PRJ_u8_ZERO;/*Already defined by where will be fill the index Todo remove ROW*/
		SSD1306_ScreanBuffer.ScreanBuffer[RowCalculate].OccurrenceCount++; /*Increment the index*/
	}
}

static SSD1306_CartToSysCords SSD1306_GetSystemCords(SSD1306_General_GraphXY CartCords)
{
	SSD1306_CartToSysCords CalvulateSysCords;
	uint8_t Module = PRJ_u8_ZERO;

	CalvulateSysCords.RowPix = PRJ_u8_ZERO;

	CalvulateSysCords.Column = (CartCords.X_Cord > SSD1306_GRPH_SYSGRPH_SIZEX ) ? SSD1306_GRPH_SYSGRPH_SIZEX : CartCords.X_Cord ;
	CalvulateSysCords.RowNum = SSD1306_MAX_ROW_INDEX - (CartCords.Y_Cord / SSD1306_GRPH_SYSGRPH_SIZEY);
	Module = CartCords.Y_Cord % SSD1306_GRPH_SYSGRPH_SIZEY;
	if(Module != PRJ_u8_ZERO)
	{
		CalvulateSysCords.RowPix = (SSD1306_GRPH_SYSGRPH_SIZEY - Module );
	}


	return CalvulateSysCords;
}


void SSD1306Graph_TestFunct(void)
{
	int16_t Buffer[10];
	uint8_t Sizebuff = 5;
	uint8_t SystemBuffer[12];
	uint8_t index;
	SSD1306_General_Cords GenerateCords;
	GrapicInf GraphInfo;
	/*Cords 2D */
	SSD1306_General_GraphXY Circle_2D[36];

	GenerateCords.TypeGraph = Circle;
	GenerateCords.Radius = 9;

	for (index = PRJ_u8_ZERO; index < GLB_Usr_Array_Size_uint8(SystemBuffer); ++index)
	{
		SystemBuffer[index] = PRJ_u8_ZERO;
	}
	GenerateCords.X_Start = 18;
	GenerateCords.Y_Start = 18;

#if(SSD1306_TestLine == 1)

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
#endif
	/*Test circle */
	SSD1306_GrapicsGenerateCircle(GenerateCords,Circle_2D,GLB_Usr_Array_Size_uint8(Circle_2D));
	(void)SSD1306_TransformCordsToSystemCords(GenerateCords,Circle_2D,GLB_Usr_Array_Size_uint8(Circle_2D));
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

/*Function to generate a circle*/
static bool SSD1306_GrapicsGenerateCircle(const SSD1306_General_Cords DefinedCord, SSD1306_General_GraphXY buffer[], uint8_t *sizeBuffer)
{
	uint16_t Radius;
	uint8_t steps;
	float axisF_Y = PRJ_u8_ZERO;
	int16_t axis_Y = PRJ_u8_ZERO;

	if(DefinedCord.TypeGraph == Circle )
	{
		Radius = DefinedCord.Radius*DefinedCord.Radius;
		steps = DefinedCord.Radius;
		for(steps = PRJ_u8_ZERO; steps < DefinedCord.Radius;steps++)
		{
			/*Circle formula*/
			axisF_Y = Q_rsqrt( (Radius)- ((DefinedCord.Radius - steps)*(DefinedCord.Radius - steps)) );
			/*1 part*/
			axis_Y =  SSD1306_RoundValue(axisF_Y);
			buffer[steps].Y_Cord = axis_Y+ DefinedCord.Y_Start;
			buffer[steps].X_Cord = ((DefinedCord.Radius) - steps) + (DefinedCord.X_Start);
			/*4 part*/
			buffer[ steps + ((DefinedCord.Radius )*3) ].Y_Cord = axis_Y + DefinedCord.Y_Start;
			buffer[ steps + ((DefinedCord.Radius )*3) ].X_Cord = (DefinedCord.X_Start) - ((DefinedCord.Radius ) - steps) ;
			/*2 part*/
			buffer[ steps + (DefinedCord.Radius ) ].Y_Cord = DefinedCord.Y_Start - axis_Y;
			buffer[ steps + (DefinedCord.Radius ) ].X_Cord = ((DefinedCord.Radius ) - steps) + (DefinedCord.X_Start);
			/*3 part*/
			buffer[ steps + ((DefinedCord.Radius )*2) ].Y_Cord = DefinedCord.Y_Start - axis_Y;
			buffer[ steps + ((DefinedCord.Radius )*2) ].X_Cord = (DefinedCord.X_Start) - ((DefinedCord.Radius ) - steps) ;
		}

	}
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

static void SSD1306_SendToScreen(void)
{
	SSD1306_IMG_SetArea_Syst SetAreaDrawSCR;
	uint16_t IndexBuffer = PRJ_u8_ZERO;
	uint8_t IndexLayers = PRJ_u8_ZERO;
	uint8_t CheckLastValue = PRJ_u8_ZERO;
	uint8_t LastValue = PRJ_u8_ZERO;
	/*Use the global variable for request draw on screen*/
	/*SSD1306_IMG_Draw_IMG_BY_Syst() */
	for (IndexLayers = PRJ_u8_ZERO; IndexLayers < GLB_Usr_Array_Size_uint8(SSD1306_ScreanBuffer.ScreanBuffer); IndexLayers++)
	{
		if(SSD1306_ScreanBuffer.ScreanBuffer[IndexLayers].OccurrenceCount > PRJ_u8_ZERO)
		{
			SetAreaDrawSCR.SSD1306_IMG_Column_Str = SSD1306_ScreanBuffer.ScreanBuffer[IndexLayers].SysCords[PRJ_u8_ZERO].Column;
			SetAreaDrawSCR.SSD1306_IMG_Column_End = SSD1306_ScreanBuffer.ScreanBuffer[IndexLayers].SysCords[PRJ_u8_ZERO].Column;
			SetAreaDrawSCR.SSD1306_IMG_ROW_Str = IndexLayers;
			SetAreaDrawSCR.SSD1306_IMG_ROW_End = IndexLayers;

			for (IndexBuffer = PRJ_u8_ZERO; IndexBuffer < SSD1306_ScreanBuffer.ScreanBuffer[IndexLayers].OccurrenceCount; IndexBuffer++)
			{
				SetAreaDrawSCR.SSD1306_IMG_Column_Str = SSD1306_ScreanBuffer.ScreanBuffer[IndexLayers].SysCords[IndexBuffer].Column;
				SetAreaDrawSCR.SSD1306_IMG_Column_End = SSD1306_ScreanBuffer.ScreanBuffer[IndexLayers].SysCords[IndexBuffer].Column;
				SSD1306_IMG_Draw_IMG_BY_Syst(SetAreaDrawSCR,&SSD1306_ScreanBuffer.ScreanBuffer[IndexLayers].BufferDraw[IndexBuffer],PRJ_u8_ONE);

				//if()

			}
		}
	}


}


/*Adicional functions tools to generate the graphics*/

/*Use the quake arena function*/
static float Q_rsqrt( float number )
{
	long i;
	float x2, y = PRJ_u8_ZERO;
	const float threehalfs = 1.5F;
	if(number != PRJ_u8_ZERO)
	{
		x2 = number * 0.5F;
		y  = number;
		i  = * ( long * ) &y;                       // evil floating point bit level hacking
		i  = 0x5f3759df - ( i >> 1 );               // what the fuck?
		y  = * ( float * ) &i;
		y  = y * ( threehalfs - ( x2 * y * y ) );   // 1st iteration
		//y  = y * ( threehalfs - ( x2 * y * y ) );   // 2nd iteration, this can be removed
		y  = 1/y;
	}

	return y;
}

static uint16_t SSD1306_RoundValue(float RoundValue)
{
	uint16_t Unitvalue = (uint16_t)RoundValue;

	( RoundValue - Unitvalue) > 0.5 ? Unitvalue++ : Unitvalue;

	return Unitvalue;
}



