/*
 * SSD1306_Graphics.h
 *
 *  Created on: Jun 9, 2025
 *      Author: admin
 */

#ifndef SSD1306_LIB_SSD1306_GRAPHICS_H_
#define SSD1306_LIB_SSD1306_GRAPHICS_H_

#include "main.h"
#include "SSD1306_IMG_CNG.h"

/*----------- Declare Defines -----------*/
#define SSD1306_GRPH_SYSGRPH_SIZEY ((uint8_t)8) 	/*Number of row for screen*/
#define SSD1306_GRPH_SYSGRPH_SIZEX ((uint8_t)128)	/*Number of columns for screen*/

typedef enum
{
	Line = 0,
	Circle,
	Square,
}TypeGrphic;


/*Normally used for circle or cords that are 2d graphics*/
typedef struct
{
	uint8_t X_Cord;
	uint8_t Y_Cord;
}SSD1306_General_GraphXY;

typedef struct
{
	TypeGrphic TypeGraph;
	uint8_t X_Start;
	uint8_t X_End;
	uint8_t Y_Start;
	uint8_t Y_End;
	/*Circle Cords*/
	uint8_t Radius;
}SSD1306_General_Cords;


extern void SSD1306Graph_Init(void);

extern void SSD1306Graph_TestFunct(void);

#endif /* SSD1306_LIB_SSD1306_GRAPHICS_H_ */
