/*
 * AMG8833_COM.c
 *
 *  Created on: Apr 12, 2025
 *      Author: eduar
 */
#include "AMG8833_COM.h"
#include "main.h"
#include "i2c_base.h"

/*Defines*/
#define  AMG8833_NumPix		((uint8_t)64)/*8x8*/
#define  AMG8833_1Second	((uint16_t)1000) /*Task 1 ms */
#define  NumPixByRecords	((uint8_t)16)/*8x8*/
/*Define structures*/

typedef struct commands_Def
{
	uint8_t Command_Value;
	uint8_t Access_R_W;
}AMG8833_Register_Comm;


/*default config*/
Config_AMG8833 Defaul_Config_AMG8833[] =
{
		{Setting_Power_control_register,	Setting_Power_normal_mode},
		{Setting_frame_rate_register, 		Setting_frame_rate_register_10FPS},
		{Setting_interrupt_control_register,(Setting_interrupt_control_register_INTMOD_Absolute_value|Setting_interrupt_control_register_INTEN_inactive)},
};

/*Info for Registers */
AMG8833_Register_Comm AMG8833_Commands[] =
{
  /*Register  allowed access*/
	{0x00,	 0x00},	  		/*No used*/
	{0x00,   Read_Write},     /*1   Setting_Power_control_register    ((uint8_t)1)*/
	{0x01,   OnlyWrite},     /*2   Reset_register    ((uint8_t)2)*/
	{0x02,   Read_Write},     /*3   Setting_frame_rate_register    ((uint8_t)3)*/
	{0x03,   Read_Write},     /*4   Setting_interrupt_control_register    ((uint8_t)4)*/
	{0x04,   OnlyRead},     /*5   Status_register    ((uint8_t)5)*/
	{0x05,   OnlyWrite},     /*6   Status_clear_register    ((uint8_t)6)*/
	{0x06,   OnlyRead},     /*7   Reserved    ((uint8_t)7)*/
	{0x07,   Read_Write},     /*8   Setting_verage_register    ((uint8_t)8)*/
	{0x08,   Read_Write},     /*9   Setting_interrupt_upper_value_Lower_level   ((uint8_t)9)*/
	{0x09,   Read_Write},     /*10   Setting_interrupt_upper_value_Upper_level   ((uint8_t)10)*/
	{0x0A,   Read_Write},     /*11   Setting_interrupt_lower_value_Lower_level   ((uint8_t)11)*/
	{0x0B,   Read_Write},     /*12   Setting_interrupt_lower_value_Upper_level   ((uint8_t)12)*/
	{0x0C,   Read_Write},     /*13   Setting_interrupt_hysteresis_lower_value    ((uint8_t)13)*/
	{0x0D,   Read_Write},     /*14   Setting_interrupt_hysteresis_upper_value    ((uint8_t)14)*/
	{0x0E,   OnlyRead},     /*15   Thermistor_Output_Value_Lower_level   ((uint8_t)15)*/
	{0x0F,   OnlyRead},     /*16   Thermistor_Output_Value_Upper_level   ((uint8_t)16)*/
	{0x10,   OnlyRead},     /*17   Pixel_1~8_Interrupt_Result    ((uint8_t)17)*/
	{0x11,   OnlyRead},     /*18   Pixel_9~16_Interrupt_Result    ((uint8_t)18)*/
	{0x12,   OnlyRead},     /*19   Pixel_17~24_Interrupt_Result    ((uint8_t)19)*/
	{0x13,   OnlyRead},     /*20   Pixel_25~32_Interrupt_Result    ((uint8_t)20)*/
	{0x14,   OnlyRead},     /*21   Pixel_33~40_Interrupt_Result    ((uint8_t)21)*/
	{0x15,   OnlyRead},     /*22   Pixel_41~48_Interrupt_Result    ((uint8_t)22)*/
	{0x16,   OnlyRead},     /*23   Pixel_49~56_Interrupt_Result    ((uint8_t)23)*/
	{0x17,   OnlyRead},     /*24   Pixel_57~64_Interrupt_Result    ((uint8_t)24)*/
	{0x1F,   OnlyRead},     /*25   Setting_average_mode.    ((uint8_t)25)*/
	{0x80,   OnlyRead},     /*26   Pixel_1_Output_Value_Lower_Level   ((uint8_t)26)*/
	{0x81,   OnlyRead},     /*27   Pixel_1_Output_Value_Upper_Level   ((uint8_t)27)*/
	{0x82,   OnlyRead},     /*28   Pixel_2_Output_Value_Lower_Level   ((uint8_t)28)*/
	{0x83,   OnlyRead},     /*29   Pixel_2_Output_Value_Upper_Level   ((uint8_t)29)*/
	{0x84,   OnlyRead},     /*30   Pixel_3_Output_Value_Lower_Level   ((uint8_t)30)*/
	{0x85,   OnlyRead},     /*31   Pixel_3_Output_Value_Upper_Level   ((uint8_t)31)*/
	{0x86,   OnlyRead},     /*32   Pixel_4_Output_Value_Lower_Level   ((uint8_t)32)*/
	{0x87,   OnlyRead},     /*33   Pixel_4_Output_Value_Upper_Level   ((uint8_t)33)*/
	{0x88,   OnlyRead},     /*34   Pixel_5_Output_Value_Lower_Level   ((uint8_t)34)*/
	{0x89,   OnlyRead},     /*35   Pixel_5_Output_Value_Upper_Level   ((uint8_t)35)*/
	{0x8A,   OnlyRead},     /*36   Pixel_6_Output_Value_Lower_Level   ((uint8_t)36)*/
	{0x8B,   OnlyRead},     /*37   Pixel_6_Output_Value_Upper_Level   ((uint8_t)37)*/
	{0x8C,   OnlyRead},     /*38   Pixel_7_Output_Value_Lower_Level   ((uint8_t)38)*/
	{0x8D,   OnlyRead},     /*39   Pixel_7_Output_Value_Upper_Level   ((uint8_t)39)*/
	{0x8E,   OnlyRead},     /*40   Pixel_8_Output_Value_Lower_Level   ((uint8_t)40)*/
	{0x8F,   OnlyRead},     /*41   Pixel_8_Output_Value_Upper_Level   ((uint8_t)41)*/
	{0x90,   OnlyRead},     /*42   Pixel_9_Output_Value_Lower_Level   ((uint8_t)42)*/
	{0x91,   OnlyRead},     /*43   Pixel_9_Output_Value_Upper_Level   ((uint8_t)43)*/
	{0x92,   OnlyRead},     /*44   Pixel_10_Output_Value_Lower_Level   ((uint8_t)44)*/
	{0x93,   OnlyRead},     /*45   Pixel_10_Output_Value_Upper_Level   ((uint8_t)45)*/
	{0x94,   OnlyRead},     /*46   Pixel_11_Output_Value_Lower_Level   ((uint8_t)46)*/
	{0x95,   OnlyRead},     /*47   Pixel_11_Output_Value_Upper_Level   ((uint8_t)47)*/
	{0x96,   OnlyRead},     /*48   Pixel_12_Output_Value_Lower_Level   ((uint8_t)48)*/
	{0x97,   OnlyRead},     /*49   Pixel_12_Output_Value_Upper_Level   ((uint8_t)49)*/
	{0x98,   OnlyRead},     /*50   Pixel_13_Output_Value_Lower_Level   ((uint8_t)50)*/
	{0x99,   OnlyRead},     /*51   Pixel_13_Output_Value_Upper_Level   ((uint8_t)51)*/
	{0x9A,   OnlyRead},     /*52   Pixel_14_Output_Value_Lower_Level   ((uint8_t)52)*/
	{0x9B,   OnlyRead},     /*53   Pixel_14_Output_Value_Upper_Level   ((uint8_t)53)*/
	{0x9C,   OnlyRead},     /*54   Pixel_15_Output_Value_Lower_Level   ((uint8_t)54)*/
	{0x9D,   OnlyRead},     /*55   Pixel_15_Output_Value_Upper_Level   ((uint8_t)55)*/
	{0x9E,   OnlyRead},     /*56   Pixel_16_Output_Value_Lower_Level   ((uint8_t)56)*/
	{0x9F,   OnlyRead},     /*57   Pixel_16_Output_Value_Upper_Level   ((uint8_t)57)*/
	{0xA0,   OnlyRead},     /*58   Pixel_17_Output_Value_Lower_Level   ((uint8_t)58)*/
	{0xA1,   OnlyRead},     /*59   Pixel_17_Output_Value_Upper_Level   ((uint8_t)59)*/
	{0xA2,   OnlyRead},     /*60   Pixel_18_Output_Value_Lower_Level   ((uint8_t)60)*/
	{0xA3,   OnlyRead},     /*61   Pixel_18_Output_Value_Upper_Level   ((uint8_t)61)*/
	{0xA4,   OnlyRead},     /*62   Pixel_19_Output_Value_Lower_Level   ((uint8_t)62)*/
	{0xA5,   OnlyRead},     /*63   Pixel_19_Output_Value_Upper_Level   ((uint8_t)63)*/
	{0xA6,   OnlyRead},     /*64   Pixel_20_Output_Value_Lower_Level   ((uint8_t)64)*/
	{0xA7,   OnlyRead},     /*65   Pixel_20_Output_Value_Upper_Level   ((uint8_t)65)*/
	{0xA8,   OnlyRead},     /*66   Pixel_21_Output_Value_Lower_Level   ((uint8_t)66)*/
	{0xA9,   OnlyRead},     /*67   Pixel_21_Output_Value_Upper_Level   ((uint8_t)67)*/
	{0xAA,   OnlyRead},     /*68   Pixel_22_Output_Value_Lower_Level   ((uint8_t)68)*/
	{0xAB,   OnlyRead},     /*69   Pixel_22_Output_Value_Upper_Level   ((uint8_t)69)*/
	{0xAC,   OnlyRead},     /*70   Pixel_23_Output_Value_Lower_Level   ((uint8_t)70)*/
	{0xAD,   OnlyRead},     /*71   Pixel_23_Output_Value_Upper_Level   ((uint8_t)71)*/
	{0xAE,   OnlyRead},     /*72   Pixel_24_Output_Value_Lower_Level   ((uint8_t)72)*/
	{0xAF,   OnlyRead},     /*73   Pixel_24_Output_Value_Upper_Level   ((uint8_t)73)*/
	{0xB0,   OnlyRead},     /*74   Pixel_25_Output_Value_Lower_Level   ((uint8_t)74)*/
	{0xB1,   OnlyRead},     /*75   Pixel_25_Output_Value_Upper_Level   ((uint8_t)75)*/
	{0xB2,   OnlyRead},     /*76   Pixel_26_Output_Value_Lower_Level   ((uint8_t)76)*/
	{0xB3,   OnlyRead},     /*77   Pixel_26_Output_Value_Upper_Level   ((uint8_t)77)*/
	{0xB4,   OnlyRead},     /*78   Pixel_27_Output_Value_Lower_Level   ((uint8_t)78)*/
	{0xB5,   OnlyRead},     /*79   Pixel_27_Output_Value_Upper_Level   ((uint8_t)79)*/
	{0xB6,   OnlyRead},     /*80   Pixel_28_Output_Value_Lower_Level   ((uint8_t)80)*/
	{0xB7,   OnlyRead},     /*81   Pixel_28_Output_Value_Upper_Level   ((uint8_t)81)*/
	{0xB8,   OnlyRead},     /*82   Pixel_29_Output_Value_Lower_Level   ((uint8_t)82)*/
	{0xB9,   OnlyRead},     /*83   Pixel_29_Output_Value_Upper_Level   ((uint8_t)83)*/
	{0xBA,   OnlyRead},     /*84   Pixel_30_Output_Value_Lower_Level   ((uint8_t)84)*/
	{0xBB,   OnlyRead},     /*85   Pixel_30_Output_Value_Upper_Level   ((uint8_t)85)*/
	{0xBC,   OnlyRead},     /*86   Pixel_31_Output_Value_Lower_Level   ((uint8_t)86)*/
	{0xBD,   OnlyRead},     /*87   Pixel_31_Output_Value_Upper_Level   ((uint8_t)87)*/
	{0xBE,   OnlyRead},     /*88   Pixel_32_Output_Value_Lower_Level   ((uint8_t)88)*/
	{0xBF,   OnlyRead},     /*89   Pixel_32_Output_Value_Upper_Level   ((uint8_t)89)*/
	{0xC0,   OnlyRead},     /*90   Pixel_33_Output_Value_Lower_Level   ((uint8_t)90)*/
	{0xC1,   OnlyRead},     /*91   Pixel_33_Output_Value_Upper_Level   ((uint8_t)91)*/
	{0xC2,   OnlyRead},     /*92   Pixel_34_Output_Value_Lower_Level   ((uint8_t)92)*/
	{0xC3,   OnlyRead},     /*93   Pixel_34_Output_Value_Upper_Level   ((uint8_t)93)*/
	{0xC4,   OnlyRead},     /*94   Pixel_35_Output_Value_Lower_Level   ((uint8_t)94)*/
	{0xC5,   OnlyRead},     /*95   Pixel_35_Output_Value_Upper_Level   ((uint8_t)95)*/
	{0xC6,   OnlyRead},     /*96   Pixel_36_Output_Value_Lower_Level   ((uint8_t)96)*/
	{0xC7,   OnlyRead},     /*97   Pixel_36_Output_Value_Upper_Level   ((uint8_t)97)*/
	{0xC8,   OnlyRead},     /*98   Pixel_37_Output_Value_Lower_Level   ((uint8_t)98)*/
	{0xC9,   OnlyRead},     /*99   Pixel_37_Output_Value_Upper_Level   ((uint8_t)99)*/
	{0xCA,   OnlyRead},     /*100   Pixel_38_Output_Value_Lower_Level   ((uint8_t)100)*/
	{0xCB,   OnlyRead},     /*101   Pixel_38_Output_Value_Upper_Level   ((uint8_t)101)*/
	{0xCC,   OnlyRead},     /*102   Pixel_39_Output_Value_Lower_Level   ((uint8_t)102)*/
	{0xCD,   OnlyRead},     /*103   Pixel_39_Output_Value_Upper_Level   ((uint8_t)103)*/
	{0xCE,   OnlyRead},     /*104   Pixel_40_Output_Value_Lower_Level   ((uint8_t)104)*/
	{0xCF,   OnlyRead},     /*105   Pixel_40_Output_Value_Upper_Level   ((uint8_t)105)*/
	{0xD0,   OnlyRead},     /*106   Pixel_41_Output_Value_Lower_Level   ((uint8_t)106)*/
	{0xD1,   OnlyRead},     /*107   Pixel_41_Output_Value_Upper_Level   ((uint8_t)107)*/
	{0xD2,   OnlyRead},     /*108   Pixel_42_Output_Value_Lower_Level   ((uint8_t)108)*/
	{0xD3,   OnlyRead},     /*109   Pixel_42_Output_Value_Upper_Level   ((uint8_t)109)*/
	{0xD4,   OnlyRead},     /*110   Pixel_43_Output_Value_Lower_Level   ((uint8_t)110)*/
	{0xD5,   OnlyRead},     /*111   Pixel_43_Output_Value_Upper_Level   ((uint8_t)111)*/
	{0xD6,   OnlyRead},     /*112   Pixel_44_Output_Value_Lower_Level   ((uint8_t)112)*/
	{0xD7,   OnlyRead},     /*113   Pixel_44_Output_Value_Upper_Level   ((uint8_t)113)*/
	{0xD8,   OnlyRead},     /*114   Pixel_45_Output_Value_Lower_Level   ((uint8_t)114)*/
	{0xD9,   OnlyRead},     /*115   Pixel_45_Output_Value_Upper_Level   ((uint8_t)115)*/
	{0xDA,   OnlyRead},     /*116   Pixel_46_Output_Value_Lower_Level   ((uint8_t)116)*/
	{0xDB,   OnlyRead},     /*117   Pixel_46_Output_Value_Upper_Level   ((uint8_t)117)*/
	{0xDC,   OnlyRead},     /*118   Pixel_47_Output_Value_Lower_Level   ((uint8_t)118)*/
	{0xDD,   OnlyRead},     /*119   Pixel_47_Output_Value_Upper_Level   ((uint8_t)119)*/
	{0xDE,   OnlyRead},     /*120   Pixel_48_Output_Value_Lower_Level   ((uint8_t)120)*/
	{0xDF,   OnlyRead},     /*121   Pixel_48_Output_Value_Upper_Level   ((uint8_t)121)*/
	{0xE0,   OnlyRead},     /*122   Pixel_49_Output_Value_Lower_Level   ((uint8_t)122)*/
	{0xE1,   OnlyRead},     /*123   Pixel_49_Output_Value_Upper_Level   ((uint8_t)123)*/
	{0xE2,   OnlyRead},     /*124   Pixel_50_Output_Value_Lower_Level   ((uint8_t)124)*/
	{0xE3,   OnlyRead},     /*125   Pixel_50_Output_Value_Upper_Level   ((uint8_t)125)*/
	{0xE4,   OnlyRead},     /*126   Pixel_51_Output_Value_Lower_Level   ((uint8_t)126)*/
	{0xE5,   OnlyRead},     /*127   Pixel_51_Output_Value_Upper_Level   ((uint8_t)127)*/
	{0xE6,   OnlyRead},     /*128   Pixel_52_Output_Value_Lower_Level   ((uint8_t)128)*/
	{0xE7,   OnlyRead},     /*129   Pixel_52_Output_Value_Upper_Level   ((uint8_t)129)*/
	{0xE8,   OnlyRead},     /*130   Pixel_53_Output_Value_Lower_Level   ((uint8_t)130)*/
	{0xE9,   OnlyRead},     /*131   Pixel_53_Output_Value_Upper_Level   ((uint8_t)131)*/
	{0xEA,   OnlyRead},     /*132   Pixel_54_Output_Value_Lower_Level   ((uint8_t)132)*/
	{0xEB,   OnlyRead},     /*133   Pixel_54_Output_Value_Upper_Level   ((uint8_t)133)*/
	{0xEC,   OnlyRead},     /*134   Pixel_55_Output_Value_Lower_Level   ((uint8_t)134)*/
	{0xED,   OnlyRead},     /*135   Pixel_55_Output_Value_Upper_Level   ((uint8_t)135)*/
	{0xEE,   OnlyRead},     /*136   Pixel_56_Output_Value_Lower_Level   ((uint8_t)136)*/
	{0xEF,   OnlyRead},     /*137   Pixel_56_Output_Value_Upper_Level   ((uint8_t)137)*/
	{0xF0,   OnlyRead},     /*138   Pixel_57_Output_Value_Lower_Level   ((uint8_t)138)*/
	{0xF1,   OnlyRead},     /*139   Pixel_57_Output_Value_Upper_Level   ((uint8_t)139)*/
	{0xF2,   OnlyRead},     /*140   Pixel_58_Output_Value_Lower_Level   ((uint8_t)140)*/
	{0xF3,   OnlyRead},     /*141   Pixel_58_Output_Value_Upper_Level   ((uint8_t)141)*/
	{0xF4,   OnlyRead},     /*142   Pixel_59_Output_Value_Lower_Level   ((uint8_t)142)*/
	{0xF5,   OnlyRead},     /*143   Pixel_59_Output_Value_Upper_Level   ((uint8_t)143)*/
	{0xF6,   OnlyRead},     /*144   Pixel_60_Output_Value_Lower_Level   ((uint8_t)144)*/
	{0xF7,   OnlyRead},     /*145   Pixel_60_Output_Value_Upper_Level   ((uint8_t)145)*/
	{0xF8,   OnlyRead},     /*146   Pixel_61_Output_Value_Lower_Level   ((uint8_t)146)*/
	{0xF9,   OnlyRead},     /*147   Pixel_61_Output_Value_Upper_Level   ((uint8_t)147)*/
	{0xFA,   OnlyRead},     /*148   Pixel_62_Output_Value_Lower_Level   ((uint8_t)148)*/
	{0xFB,   OnlyRead},     /*149   Pixel_62_Output_Value_Upper_Level   ((uint8_t)149)*/
	{0xFC,   OnlyRead},     /*150   Pixel_63_Output_Value_Lower_Level   ((uint8_t)150)*/
	{0xFD,   OnlyRead},     /*151   Pixel_63_Output_Value_Upper_Level   ((uint8_t)151)*/
	{0xFE,   OnlyRead},     /*152   Pixel_64_Output_Value_Lower_Level   ((uint8_t)152)*/
	{0xFF,   OnlyRead},     /*153   Pixel_64_Output_Value_Upper_Level   ((uint8_t)153)*/

};

/*Declare variables*/
static uint16_t BufferTemp[AMG8833_NumPix];
static uint8_t BufferPix[NumPixByRecords*2];
static uint8_t ConfiguredFPS;
static uint8_t CounterReqRecord;
static uint8_t NumRecords;
static uint16_t CounterTrigerRecord;



/*Declare functions*/
static ErrorStatus WriteRegister(uint8_t Register, uint8_t Data);
static ErrorStatus WriteOnlyRegister(uint8_t Register);
static ErrorStatus ReadRegister(uint8_t Register, uint8_t Data);
static ErrorStatus ContinuesReadRegister(uint8_t *Data,uint8_t DataSize);



/*Implement functions*/

void Init_AMG8833_Comm(void)
{
	ConfiguredFPS = PRJ_u8_ONES;
	CounterReqRecord = PRJ_u8_ZERO;
	NumRecords = PRJ_u8_ZERO;
	CounterTrigerRecord = PRJ_u8_ZERO;
}

void Test_AMG8833(void)
{
	uint16_t Buffer[AMG8833_NumPix];
	Read_TempPix_AMG8833(PRJ_b_FALSE,7,14,Buffer);
}

ErrorStatus WriteRegister(uint8_t Register, uint8_t Data)
{
	ErrorStatus Stat_Write = ERROR;
	uint8_t BufferData[] = {AMG8833_Commands[Register].Command_Value,Data};
	if(AMG8833_Commands[Register].Access_R_W == Read_Write)
	{
		Stat_Write = I2C_BaseWrite(AMG8833_ADDRESS_I2C,BufferData,GLB_Usr_Array_Size_uint8(BufferData));
	}
	return Stat_Write;
}
ErrorStatus WriteOnlyRegister(uint8_t Register)
{
	ErrorStatus Stat_Write = ERROR;
	Register = AMG8833_Commands[Register].Command_Value;
	Stat_Write = I2C_BaseWrite(AMG8833_ADDRESS_I2C,&Register,PRJ_u8_ONE);
	return Stat_Write;
}

ErrorStatus ReadRegister(uint8_t Register, uint8_t Data)
{
	ErrorStatus Stat_Read = ERROR;
	if( (AMG8833_Commands[Register].Access_R_W == OnlyRead) || (AMG8833_Commands[Register].Access_R_W == Read_Write) )
	{
		Stat_Read = I2C_BaseRead(AMG8833_ADDRESS_I2C,&Data,PRJ_u8_ONE);
	}
	return Stat_Read;
}

ErrorStatus ContinuesReadRegister(uint8_t *Data,uint8_t DataSize)
{
	ErrorStatus Stat_Read = ERROR;
	Stat_Read = I2C_BaseRead(AMG8833_ADDRESS_I2C,Data,DataSize);
	return Stat_Read;
}

ErrorStatus Init_Conf_AMG8833(bool Default_cnfg,Config_AMG8833 *Cnf_Data, uint8_t SizeCnfg)
{
	uint8_t index;
	ErrorStatus StatConf = SUCCESS;

	if((Default_cnfg ==  PRJ_b_TRUE) || (Cnf_Data == NULL) )
	{
		for (index = PRJ_u8_ZERO; index < GLB_Usr_Array_Size_uint8(Defaul_Config_AMG8833); index++)
		{
			if(Defaul_Config_AMG8833[index].Register == Setting_frame_rate_register)
			{
				ConfiguredFPS = (Defaul_Config_AMG8833[index].Value == Setting_frame_rate_register_10FPS) ? 10:1;
			}
			if (WriteRegister(Defaul_Config_AMG8833[index].Register,Defaul_Config_AMG8833[index].Value) == ERROR)
			{
				StatConf = ERROR;
				break;
			}
		}
	}
	else if( (Default_cnfg == PRJ_b_FALSE) && (Cnf_Data != NULL) )
	{
		for (index = 0; index < SizeCnfg; index++)
		{
			if(WriteRegister(Cnf_Data[index].Register,Cnf_Data[index].Value) == ERROR)
			{
				StatConf = ERROR;
				break;
			}
		}
	}
	return StatConf;
}


void Run_AMG8833(void)
{
	uint8_t Buff_GetPix[NumPixByRecords*2];
	uint8_t index;
	if(ConfiguredFPS != PRJ_u8_ONES)
	{
		if(CounterTrigerRecord >= ( (AMG8833_1Second/ConfiguredFPS))/4)
		{

			if(WriteOnlyRegister(NumRecords + Pixel_1_Output_Value_Lower_Level ) == SUCCESS)
			{
				CounterReqRecord = 1;
				CounterTrigerRecord = 0;
			}
		}
		if(CounterReqRecord != PRJ_u8_ZERO)
		{
			if(CounterReqRecord == 20)
			{
				if(ContinuesReadRegister(BufferPix, NumPixByRecords*2 ) == SUCCESS)
				{
					for (index = PRJ_u8_ZERO; index < NumPixByRecords; index++)
					{
						BufferTemp[(NumRecords/2)+index] = ((BufferPix[(index*2)+1] << 8) & 0x07) | (BufferPix[(index*2)]);
					}
					/*Increment the pixel for the next request*/
					NumRecords += NumPixByRecords*2;
					if(NumRecords >= (AMG8833_NumPix*2))
					{
						NumRecords =PRJ_u8_ZERO;
					}

				}
				CounterReqRecord = PRJ_u8_ZERO;
			}
			else
			{
				CounterReqRecord++;
			}
		}
		CounterTrigerRecord++;
	}
}

ErrorStatus Read_TempPix_AMG8833(bool ReadAllPix,uint8_t InitRead_Pix,uint8_t StopReadPix, uint16_t *Buffer)
{

	ErrorStatus StatRead = ERROR;
	uint8_t StartRgister;
	uint8_t BufferGetTemp[AMG8833_NumPix*2];
	uint8_t Index;
	bool AllowRead;
	if(ReadAllPix)
	{
		InitRead_Pix = PRJ_u8_ZERO;
		StopReadPix = AMG8833_NumPix;
		AllowRead = PRJ_b_TRUE;
	}
	else
	{
		if( (InitRead_Pix >= AMG8833_NumPix) || (StopReadPix > AMG8833_NumPix))
		{
			AllowRead = PRJ_b_FALSE;
		}
	}

	if(AllowRead)
	{
		StartRgister = Pixel_1_Output_Value_Lower_Level + InitRead_Pix;
		if(WriteOnlyRegister(StartRgister) == SUCCESS)
		{
			StatRead = ContinuesReadRegister(BufferGetTemp,((StopReadPix-InitRead_Pix)*2 ));
			for (Index = PRJ_u8_ZERO; Index < (StopReadPix - InitRead_Pix); Index++)
			{
				Buffer[Index] = ( (BufferGetTemp[(Index*2)]) << 8) | BufferGetTemp[(Index*2)-1];
			}
		}
	}
	return StatRead;
}

