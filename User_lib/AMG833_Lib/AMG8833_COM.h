/*
 * AMG8833_COM.h
 *
 *  Created on: Apr 12, 2025
 *      Author: eduar
 */

#ifndef AMG833_LIB_AMG8833_COM_H_
#define AMG833_LIB_AMG8833_COM_H_

#include "main.h"

#define 	AMG8833_ADDRESS_I2C		((uint8_t)0xD0)
/*General commands*/
#define 	Setting_Power_control_register    		((uint8_t)1)
#define 	Reset_register    			((uint8_t)2)
#define 	Setting_frame_rate_register    			((uint8_t)3)
#define 	Setting_interrupt_control_register    	((uint8_t)4)
#define 	Status_register    			((uint8_t)5)
#define 	Status_clear_register    	((uint8_t)6)
#define 	Reserved    				((uint8_t)7)
#define 	Setting_Average_register    ((uint8_t)8)
#define 	Setting_interrupt_upper_value_Lower_level  	((uint8_t)9)
#define 	Setting_interrupt_upper_value_Upper_level  	((uint8_t)10)
#define 	Setting_interrupt_lower_value_Lower_level  	((uint8_t)11)
#define 	Setting_interrupt_lower_value_Upper_level  	((uint8_t)12)
#define 	Setting_interrupt_hysteresis_lower_value    ((uint8_t)13)
#define 	Setting_interrupt_hysteresis_upper_value    ((uint8_t)14)
#define 	Thermistor_Output_Value_Lower_level    		((uint8_t)15)
#define 	Thermistor_Output_Value_Upper_level    		((uint8_t)16)
#define 	Pixel_1_8_Interrupt_Result      ((uint8_t)17)
#define 	Pixel_9_16_Interrupt_Result     ((uint8_t)18)
#define 	Pixel_17_24_Interrupt_Result    ((uint8_t)19)
#define 	Pixel_25_32_Interrupt_Result    ((uint8_t)20)
#define 	Pixel_33_40_Interrupt_Result    ((uint8_t)21)
#define 	Pixel_41_48_Interrupt_Result    ((uint8_t)22)
#define 	Pixel_49_56_Interrupt_Result    ((uint8_t)23)
#define 	Pixel_57_64_Interrupt_Result    ((uint8_t)24)
#define 	Setting_average_mode            ((uint8_t)25)
#define 	Pixel_1_Output_Value_Lower_Level    ((uint8_t)26)
#define 	Pixel_1_Output_Value_Upper_Level    ((uint8_t)27)
#define 	Pixel_2_Output_Value_Lower_Level    ((uint8_t)28)
#define 	Pixel_2_Output_Value_Upper_Level    ((uint8_t)29)
#define 	Pixel_3_Output_Value_Lower_Level    ((uint8_t)30)
#define 	Pixel_3_Output_Value_Upper_Level    ((uint8_t)31)
#define 	Pixel_4_Output_Value_Lower_Level    ((uint8_t)32)
#define 	Pixel_4_Output_Value_Upper_Level    ((uint8_t)33)
#define 	Pixel_5_Output_Value_Lower_Level    ((uint8_t)34)
#define 	Pixel_5_Output_Value_Upper_Level    ((uint8_t)35)
#define 	Pixel_6_Output_Value_Lower_Level    ((uint8_t)36)
#define 	Pixel_6_Output_Value_Upper_Level    ((uint8_t)37)
#define 	Pixel_7_Output_Value_Lower_Level    ((uint8_t)38)
#define 	Pixel_7_Output_Value_Upper_Level    ((uint8_t)39)
#define 	Pixel_8_Output_Value_Lower_Level    ((uint8_t)40)
#define 	Pixel_8_Output_Value_Upper_Level    ((uint8_t)41)
#define 	Pixel_9_Output_Value_Lower_Level    ((uint8_t)42)
#define 	Pixel_9_Output_Value_Upper_Level    ((uint8_t)43)
#define 	Pixel_10_Output_Value_Lower_Level    ((uint8_t)44)
#define 	Pixel_10_Output_Value_Upper_Level    ((uint8_t)45)
#define 	Pixel_11_Output_Value_Lower_Level    ((uint8_t)46)
#define 	Pixel_11_Output_Value_Upper_Level    ((uint8_t)47)
#define 	Pixel_12_Output_Value_Lower_Level    ((uint8_t)48)
#define 	Pixel_12_Output_Value_Upper_Level    ((uint8_t)49)
#define 	Pixel_13_Output_Value_Lower_Level    ((uint8_t)50)
#define 	Pixel_13_Output_Value_Upper_Level    ((uint8_t)51)
#define 	Pixel_14_Output_Value_Lower_Level    ((uint8_t)52)
#define 	Pixel_14_Output_Value_Upper_Level    ((uint8_t)53)
#define 	Pixel_15_Output_Value_Lower_Level    ((uint8_t)54)
#define 	Pixel_15_Output_Value_Upper_Level    ((uint8_t)55)
#define 	Pixel_16_Output_Value_Lower_Level    ((uint8_t)56)
#define 	Pixel_16_Output_Value_Upper_Level    ((uint8_t)57)
#define 	Pixel_17_Output_Value_Lower_Level    ((uint8_t)58)
#define 	Pixel_17_Output_Value_Upper_Level    ((uint8_t)59)
#define 	Pixel_18_Output_Value_Lower_Level    ((uint8_t)60)
#define 	Pixel_18_Output_Value_Upper_Level    ((uint8_t)61)
#define 	Pixel_19_Output_Value_Lower_Level    ((uint8_t)62)
#define 	Pixel_19_Output_Value_Upper_Level    ((uint8_t)63)
#define 	Pixel_20_Output_Value_Lower_Level    ((uint8_t)64)
#define 	Pixel_20_Output_Value_Upper_Level    ((uint8_t)65)
#define 	Pixel_21_Output_Value_Lower_Level    ((uint8_t)66)
#define 	Pixel_21_Output_Value_Upper_Level    ((uint8_t)67)
#define 	Pixel_22_Output_Value_Lower_Level    ((uint8_t)68)
#define 	Pixel_22_Output_Value_Upper_Level    ((uint8_t)69)
#define 	Pixel_23_Output_Value_Lower_Level    ((uint8_t)70)
#define 	Pixel_23_Output_Value_Upper_Level    ((uint8_t)71)
#define 	Pixel_24_Output_Value_Lower_Level    ((uint8_t)72)
#define 	Pixel_24_Output_Value_Upper_Level    ((uint8_t)73)
#define 	Pixel_25_Output_Value_Lower_Level    ((uint8_t)74)
#define 	Pixel_25_Output_Value_Upper_Level    ((uint8_t)75)
#define 	Pixel_26_Output_Value_Lower_Level    ((uint8_t)76)
#define 	Pixel_26_Output_Value_Upper_Level    ((uint8_t)77)
#define 	Pixel_27_Output_Value_Lower_Level    ((uint8_t)78)
#define 	Pixel_27_Output_Value_Upper_Level    ((uint8_t)79)
#define 	Pixel_28_Output_Value_Lower_Level    ((uint8_t)80)
#define 	Pixel_28_Output_Value_Upper_Level    ((uint8_t)81)
#define 	Pixel_29_Output_Value_Lower_Level    ((uint8_t)82)
#define 	Pixel_29_Output_Value_Upper_Level    ((uint8_t)83)
#define 	Pixel_30_Output_Value_Lower_Level    ((uint8_t)84)
#define 	Pixel_30_Output_Value_Upper_Level    ((uint8_t)85)
#define 	Pixel_31_Output_Value_Lower_Level    ((uint8_t)86)
#define 	Pixel_31_Output_Value_Upper_Level    ((uint8_t)87)
#define 	Pixel_32_Output_Value_Lower_Level    ((uint8_t)88)
#define 	Pixel_32_Output_Value_Upper_Level    ((uint8_t)89)
#define 	Pixel_33_Output_Value_Lower_Level    ((uint8_t)90)
#define 	Pixel_33_Output_Value_Upper_Level    ((uint8_t)91)
#define 	Pixel_34_Output_Value_Lower_Level    ((uint8_t)92)
#define 	Pixel_34_Output_Value_Upper_Level    ((uint8_t)93)
#define 	Pixel_35_Output_Value_Lower_Level    ((uint8_t)94)
#define 	Pixel_35_Output_Value_Upper_Level    ((uint8_t)95)
#define 	Pixel_36_Output_Value_Lower_Level    ((uint8_t)96)
#define 	Pixel_36_Output_Value_Upper_Level    ((uint8_t)97)
#define 	Pixel_37_Output_Value_Lower_Level    ((uint8_t)98)
#define 	Pixel_37_Output_Value_Upper_Level    ((uint8_t)99)
#define 	Pixel_38_Output_Value_Lower_Level    ((uint8_t)100)
#define 	Pixel_38_Output_Value_Upper_Level    ((uint8_t)101)
#define 	Pixel_39_Output_Value_Lower_Level    ((uint8_t)102)
#define 	Pixel_39_Output_Value_Upper_Level    ((uint8_t)103)
#define 	Pixel_40_Output_Value_Lower_Level    ((uint8_t)104)
#define 	Pixel_40_Output_Value_Upper_Level    ((uint8_t)105)
#define 	Pixel_41_Output_Value_Lower_Level    ((uint8_t)106)
#define 	Pixel_41_Output_Value_Upper_Level    ((uint8_t)107)
#define 	Pixel_42_Output_Value_Lower_Level    ((uint8_t)108)
#define 	Pixel_42_Output_Value_Upper_Level    ((uint8_t)109)
#define 	Pixel_43_Output_Value_Lower_Level    ((uint8_t)110)
#define 	Pixel_43_Output_Value_Upper_Level    ((uint8_t)111)
#define 	Pixel_44_Output_Value_Lower_Level    ((uint8_t)112)
#define 	Pixel_44_Output_Value_Upper_Level    ((uint8_t)113)
#define 	Pixel_45_Output_Value_Lower_Level    ((uint8_t)114)
#define 	Pixel_45_Output_Value_Upper_Level    ((uint8_t)115)
#define 	Pixel_46_Output_Value_Lower_Level    ((uint8_t)116)
#define 	Pixel_46_Output_Value_Upper_Level    ((uint8_t)117)
#define 	Pixel_47_Output_Value_Lower_Level    ((uint8_t)118)
#define 	Pixel_47_Output_Value_Upper_Level    ((uint8_t)119)
#define 	Pixel_48_Output_Value_Lower_Level    ((uint8_t)120)
#define 	Pixel_48_Output_Value_Upper_Level    ((uint8_t)121)
#define 	Pixel_49_Output_Value_Lower_Level    ((uint8_t)122)
#define 	Pixel_49_Output_Value_Upper_Level    ((uint8_t)123)
#define 	Pixel_50_Output_Value_Lower_Level    ((uint8_t)124)
#define 	Pixel_50_Output_Value_Upper_Level    ((uint8_t)125)
#define 	Pixel_51_Output_Value_Lower_Level    ((uint8_t)126)
#define 	Pixel_51_Output_Value_Upper_Level    ((uint8_t)127)
#define 	Pixel_52_Output_Value_Lower_Level    ((uint8_t)128)
#define 	Pixel_52_Output_Value_Upper_Level    ((uint8_t)129)
#define 	Pixel_53_Output_Value_Lower_Level    ((uint8_t)130)
#define 	Pixel_53_Output_Value_Upper_Level    ((uint8_t)131)
#define 	Pixel_54_Output_Value_Lower_Level    ((uint8_t)132)
#define 	Pixel_54_Output_Value_Upper_Level    ((uint8_t)133)
#define 	Pixel_55_Output_Value_Lower_Level    ((uint8_t)134)
#define 	Pixel_55_Output_Value_Upper_Level    ((uint8_t)135)
#define 	Pixel_56_Output_Value_Lower_Level    ((uint8_t)136)
#define 	Pixel_56_Output_Value_Upper_Level    ((uint8_t)137)
#define 	Pixel_57_Output_Value_Lower_Level    ((uint8_t)138)
#define 	Pixel_57_Output_Value_Upper_Level    ((uint8_t)139)
#define 	Pixel_58_Output_Value_Lower_Level    ((uint8_t)140)
#define 	Pixel_58_Output_Value_Upper_Level    ((uint8_t)141)
#define 	Pixel_59_Output_Value_Lower_Level    ((uint8_t)142)
#define 	Pixel_59_Output_Value_Upper_Level    ((uint8_t)143)
#define 	Pixel_60_Output_Value_Lower_Level    ((uint8_t)144)
#define 	Pixel_60_Output_Value_Upper_Level    ((uint8_t)145)
#define 	Pixel_61_Output_Value_Lower_Level    ((uint8_t)146)
#define 	Pixel_61_Output_Value_Upper_Level    ((uint8_t)147)
#define 	Pixel_62_Output_Value_Lower_Level    ((uint8_t)148)
#define 	Pixel_62_Output_Value_Upper_Level    ((uint8_t)149)
#define 	Pixel_63_Output_Value_Lower_Level    ((uint8_t)150)
#define 	Pixel_63_Output_Value_Upper_Level    ((uint8_t)151)
#define 	Pixel_64_Output_Value_Lower_Level    ((uint8_t)152)
#define 	Pixel_64_Output_Value_Upper_Level    ((uint8_t)153)

/*Setting_Power_control_register Values*/
#define Setting_Power_normal_mode			((uint8_t)0x00)
#define Setting_Power_Sleep_mode			((uint8_t)0x10)

/*Reset_register Values*/
#define Reset_register_Flag_reset			((uint8_t)0x30)
#define Reset_register_Initial_reset		((uint8_t)0x3F)
/*Setting_frame_rate_register Value*/
#define Setting_frame_rate_register_1FPS	((uint8_t)0x01)
#define Setting_frame_rate_register_10FPS	((uint8_t)0x00)
/*Setting_interrupt_control_register Value*/
#define Setting_interrupt_control_register_INTMOD_Absolute_value		((uint8_t)0x02)
#define Setting_interrupt_control_register_INTMOD_Difference_interrupt	((uint8_t)0x00)

#define Setting_interrupt_control_register_INTEN_active		((uint8_t)0x01)
#define Setting_interrupt_control_register_INTEN_inactive	((uint8_t)0x00)
/*Status_register Value*/
#define Status_register_OVF_IRS		((uint8_t)0x04)
#define Status_register_INTF		((uint8_t)0x02)
/*Status_clear_register Value*/
#define Status_clear_register_OVS_CLR	((uint8_t)0x04)
#define Status_clear_register_INTCLR	((uint8_t)0x02)
/*Setting_Average_register Value*/
#define Setting_Average_register_Value 	((uint8_t)0x20)
/*Setting_interrupt value level 0x08 to 0x0D*/
#define Setting_interrupt_value_Mask_L	((uint8_t)0xFF)
#define Setting_interrupt_value_Mask_H	((uint8_t)0x0F)
/*Thermistor_Output Value Mask*/
#define Thermistor_Output_L_Mask		((uint8_t)0xFF)
#define Thermistor_Output_H_Mask		((uint8_t)0x07)
#define Thermistor_Output_S_Mask		((uint8_t)0x08)

/*Defines for the structure of commands*/
#define OnlyRead	((uint8_t)0x01)
#define OnlyWrite	((uint8_t)0x02)
#define Read_Write	((uint8_t)0x04)

/*Define structures*/
typedef struct Configure_Device
{
	uint8_t Register;
	uint8_t Value;
}Config_AMG8833;

/*Define functions Externals*/
extern void Init_AMG8833_Comm(void);

extern ErrorStatus Init_Conf_AMG8833(bool Default_cnfg,Config_AMG8833 *Cnf_Data, uint8_t SizeCnfg);
extern void Run_AMG8833(void);
extern ErrorStatus Read_TempPix_AMG8833(bool ReadAllPix,uint8_t InitRead_Pix,uint8_t StopReadPix, uint16_t *Buffer);

extern void Test_AMG8833(void);

#endif /* AMG833_LIB_AMG8833_COM_H_ */
