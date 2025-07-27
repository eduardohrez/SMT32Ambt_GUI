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

typedef struct
{
	uint8_t X_Start;
	uint8_t X_End;
	uint8_t Y_Start;
	uint8_t Y_End;
}SSD1306_General_Cords;

extern void SSD1306Graph_TestFunct(void);

#endif /* SSD1306_LIB_SSD1306_GRAPHICS_H_ */
