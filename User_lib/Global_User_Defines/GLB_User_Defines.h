/*
 * GLB_User_Defines.h
 *
 *  Created on: 17 ago. 2024
 *      Author: eduar
 */

#ifndef GLOBAL_USER_DEFINES_GLB_USER_DEFINES_H_
#define GLOBAL_USER_DEFINES_GLB_USER_DEFINES_H_

#include "main.h"

typedef uint8_t bool;

#define PRJ_u8_ZERO		((uint8_t)0)
#define PRJ_u8_ONE		((uint8_t)1)
#define PRJ_u8_ONES		((uint8_t)0xFF)

#define PRJ_b_TRUE		((bool)1)
#define PRJ_b_FALSE		((bool)0)

#define GLB_Usr_Array_Size_uint8(Array)		(uint8_t)(sizeof(Array)/sizeof(Array[0]))
#define GLB_Usr_Array_Size_uint16(Array)	(uint16_t)(sizeof(Array)/sizeof(Array[0]))
#define GLB_Usr_Array_Size_uint32(Array)	(uint32_t)(sizeof(Array)/sizeof(Array[0]))


#endif /* GLOBAL_USER_DEFINES_GLB_USER_DEFINES_H_ */
