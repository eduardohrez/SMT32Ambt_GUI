/*
 * bmp_280.c
 *
 *  Created on: 11 sep. 2023
 *      Author: eduar
 */

#include "main.h"
#include "bmp_280.h"

/*Defines*/

#define sleep_mode		((uint8_t)0x00)
#define forced_mode		((uint8_t)0x01)
#define normal_mode		((uint8_t)0x03)

#define osrs_p_Skip		((uint8_t)0x00)
#define osrs_p_X1		((uint8_t)0x01)
#define osrs_p_X2		((uint8_t)0x02)
#define osrs_p_X4		((uint8_t)0x03)
#define osrs_p_X8		((uint8_t)0x04)
#define osrs_p_X16		((uint8_t)0x05)

#define osrs_t_Skip		((uint8_t)0x00)
#define osrs_t_X1		((uint8_t)0x01)
#define osrs_t_X2		((uint8_t)0x02)
#define osrs_t_X4		((uint8_t)0x03)
#define osrs_t_X8		((uint8_t)0x04)
#define osrs_t_X16		((uint8_t)0x05)

#define t_sb_0_5		((uint8_t)0x00)
#define t_sb_62_5		((uint8_t)0x01)
#define t_sb_125		((uint8_t)0x02)
#define t_sb_250		((uint8_t)0x03)
#define t_sb_500		((uint8_t)0x04)
#define t_sb_1000		((uint8_t)0x05)
#define t_sb_2000		((uint8_t)0x06)
#define t_sb_4000		((uint8_t)0x07)


#define IIR_Fil_OFF		((uint8_t)0x00)
#define IIR_Fil_1		((uint8_t)0x01)
#define IIR_Fil_2		((uint8_t)0x02)
#define IIR_Fil_4		((uint8_t)0x03)
#define IIR_Fil_8		((uint8_t)0x04)
#define IIR_Fil_16		((uint8_t)0x05)



#define Time_Stb_low_power				((uint32_t)625) /*each bit is 100 us is time standby*/
#define Time_Stb_dynamic    			((uint32_t)5) /*each bit is 100 us is time standby*/
#define Time_Stb_weather_monitoring   	((uint32_t)600000) /*each bit is 100 us is time standby*/
#define Time_Stb_Elevator		   		((uint32_t)1250) /*each bit is 100 us is time standby*/
#define Time_Stb_Drop_detection		   	((uint32_t)5) /*each bit is 100 us is time standby*/
#define Time_Stb_Indoor_navigation	   	((uint32_t)5) /*each bit is 100 us is time standby*/

#define BMP280_Modes_Number					((uint8_t)6)

/*structures define */

typedef struct BMP_state{
	uint8_t Buffer[2];
	uint8_t Last_command;
	uint8_t Error;
}BMP280;

typedef struct Use_CaseBMP
{
	uint8_t mode;
	uint8_t osrs_p;
	uint8_t osrs_t;
	uint8_t IIR_FILT;
	uint8_t t_sb;
	uint32_t Times_Stanby;
}BMP280_USECASE;

typedef struct BMP280_VAR{
	const uint8_t  Start_Address;
	const uint8_t  type_dat; /*if is signed is 1 and unsigned is 0*/
	uint16_t store_type_us;
	int16_t  store_type_s;
}BMP280_Values;

/*Variables*/
const uint8_t commands_BMP280[] =
{
		0XFC,
		0XFB,
		0XFA,
		0XF9,
		0XF8,
		0XF7,
		0XF5,
		0XF4,
		0XF3,
		0XE0,
		0XD0
};

enum commands_BMP{
	temp_xlsb = 0,
	temp_lsb,
	temp_msb,
	press_xlsb,
	press_lsb,
	press_msb,
	config,
	ctrl_meas,
	status,
	reset,
	id
};

enum BMP28_Cal{
	dig_t1 = 0,
	dig_t2,
	dig_t3,
	dig_p1,
	dig_p2,
	dig_p3,
	dig_p4,
	dig_p5,
	dig_p6,
	dig_p7,
	dig_p8,
	dig_p9,
};

const uint8_t CMD_Read_Temperatur[] =
{
		temp_msb,
		temp_lsb,
		temp_xlsb
};

const uint8_t CMD_Read_press[] =
{
		press_msb,
		press_lsb,
		press_xlsb
};

BMP280_USECASE BPM280_MODE[BMP280_Modes_Number] =
{
		{normal_mode, osrs_p_X16, osrs_t_X2, IIR_Fil_4,	  t_sb_62_5, Time_Stb_low_power},
		{normal_mode, osrs_p_X4,  osrs_t_X1, IIR_Fil_16,  t_sb_0_5,  Time_Stb_dynamic},
		{forced_mode, osrs_p_X1,  osrs_t_X1, IIR_Fil_OFF, t_sb_4000,  Time_Stb_weather_monitoring},
		{normal_mode, osrs_p_X4,  osrs_t_X1, IIR_Fil_4,   t_sb_125,   Time_Stb_Elevator},
		{normal_mode, osrs_p_X2,  osrs_t_X1, IIR_Fil_OFF, t_sb_0_5,   Time_Stb_Drop_detection},
		{normal_mode, osrs_p_X16, osrs_t_X2, IIR_Fil_16,  t_sb_0_5,   Time_Stb_Indoor_navigation}
};

BMP280_Values BMP280_values_trim[] =
{
		{0x88, 0, 0, 0},	/*dig_T1*/
		{0x8A, 1, 0, 0},	/*dig_T2*/
		{0x8C, 1, 0, 0},	/*dig_T3*/
		{0x8E, 0, 0, 0},	/*dig_p1*/
		{0x90, 1, 0, 0},	/*dig_p2*/
		{0x92, 1, 0, 0},	/*dig_p3*/
		{0x94, 1, 0, 0},	/*dig_p4*/
		{0x96, 1, 0, 0},	/*dig_p5*/
		{0x98, 1, 0, 0},	/*dig_p6*/
		{0x9A, 1, 0, 0},	/*dig_p7*/
		{0x9C, 1, 0, 0},	/*dig_p8*/
		{0x9E, 1, 0, 0},	/*dig_p9*/

};


uint8_t BMP280_Buffer[2];
BMP280 BMP280_State;
static int32_t bmp280_tfine;

/*Locals Function */
static  void ReadI2C_BMP280(uint8_t command, uint8_t* buff_out);
static  uint8_t WriteI2C_BMP280(uint8_t command, uint8_t* buff_in, uint8_t Ver_enable);
static  void GetAll_Configuration(void);
static  void GetTemp_conf(void);
static  void Getpress_conf(void);
static  void  ReadI2C_BMP280_Calib(uint8_t command, uint8_t* buff_out);



void BMP_280_initVariables(void)
{
	BMP280_State.Buffer[0] = 0;
	BMP280_State.Error = False;
	BMP280_State.Last_command = 0;
}

void  ReadI2C_BMP280(uint8_t command, uint8_t* buff_out)
{
	uint8_t ret = 1;

	if( HAL_OK != HAL_I2C_Master_Transmit(Get_I2C_BASE(), BMP280_ADDRESS, &commands_BMP280[command], 1, 1) )
	{
		ret = 1;
	}

	if( 0 != ret )
	{
		ret = HAL_I2C_Master_Receive(Get_I2C_BASE(), BMP280_ADDRESS, buff_out, 1, 1);
	}
	BMP280_State.Error = ret;

}

void  ReadI2C_BMP280_Calib(uint8_t command, uint8_t* buff_out)
{

	uint8_t ret = 0;
	uint8_t command_out;
	uint8_t index;
	uint8_t Hal_status;
	for (index = 0; index < 2; index++)
	{
		command_out = (BMP280_values_trim[command].Start_Address + index);

		Hal_status = HAL_I2C_Master_Transmit(Get_I2C_BASE(), BMP280_ADDRESS, &command_out, 1, 1);
		if( HAL_OK !=  Hal_status)
		{
			ret = 1;
		}

		if( 0 == ret )
		{
			ret = HAL_I2C_Master_Receive(Get_I2C_BASE(), BMP280_ADDRESS, &buff_out[index], 1, 1);
		}
		BMP280_State.Error = ret;
	}
}

uint8_t WriteI2C_BMP280(uint8_t command, uint8_t* buff_in, uint8_t Ver_enable)
{
	uint8_t buffer_sent[2] = {commands_BMP280[command], buff_in[0]};
	uint8_t buffer_recive[2];
	uint8_t verif = 0xFF;
	BMP280_State.Error = HAL_I2C_Master_Transmit(Get_I2C_BASE(),BMP280_ADDRESS,buffer_sent,2,1);
	if(HAL_OK == BMP280_State.Error )
	{
		if(True == Ver_enable)
		{
			ReadI2C_BMP280(command, buffer_recive);
			if( (HAL_OK == BMP280_State.Error) && buffer_recive[0] == buffer_sent[1])
			{
				verif = True;
			}
			else
			{
				verif = False;
			}
		}
	}
	return verif;
}

 uint8_t init_BMP280(void)
{
	 uint8_t ret = 0;
	 uint8_t error = 0;

	 BMP_280_initVariables();

	 ReadI2C_BMP280(id, BMP280_Buffer);

	 if(BMP280_Buffer[0] == 0x58 )
	 {
		 ret = 1;
	 }
	 else if (error == 1)
	 {

	}
	 return ret;
}

uint8_t BMP280_Configure_Mode(BMP280_Config Mode_conf)
{
	uint8_t buffer[2];
	uint8_t verif_comand = 0;
	uint8_t ret_val = False;
	/*send osrs_t*/
	if(Mode_conf < BMP280_Modes_Number )
	{
		/*Generate the message ctr measure*/
		buffer[0] = (BPM280_MODE[Mode_conf].osrs_t << 5) | (BPM280_MODE[Mode_conf].osrs_p << 2) | (BPM280_MODE[Mode_conf].mode);

		verif_comand |= WriteI2C_BMP280(ctrl_meas, &buffer[0],True );

		/*Generate the message configuration*/
		buffer[1] = (BPM280_MODE[Mode_conf].t_sb << 5)  | (BPM280_MODE[Mode_conf].IIR_FILT << 2);

		verif_comand |= WriteI2C_BMP280(config , &buffer[1],True );
		if(False == BMP280_State.Error && True == verif_comand)
		{
			ret_val = True;
		}

	}


	return ret_val;
}

void GetAll_Configuration(void)
{
	uint8_t index;
	uint8_t buffer[2];

	for (index = dig_t1; index <= dig_p9; index++)
	{
		ReadI2C_BMP280_Calib(index,buffer);
		if( False == BMP280_State.Error   )
		{
			if( 1 == BMP280_values_trim[index].type_dat )
			{
				BMP280_values_trim[index].store_type_s = (int16_t) ( ( ((int16_t)buffer[1])<<8) | ( (int16_t)buffer[0]) );
			}
			else
			{
				BMP280_values_trim[index].store_type_us = (uint16_t) ( ( ((uint16_t)buffer[1])<<8) | ( (uint16_t)buffer[0]) );
			}
		}
	}
}

void GetTemp_conf(void)
{
	uint8_t index;
	uint8_t buffer[2];

	for (index = dig_p1; index <= dig_p9; index++)
	{
		ReadI2C_BMP280_Calib(index,buffer);
		if( False == BMP280_State.Error   )
		{
			if( 1 == BMP280_values_trim[index].type_dat )
			{
				BMP280_values_trim[index].store_type_s = (int16_t) ( ( ((int16_t)buffer[1])<<8) | ( (int16_t)buffer[0]) );
			}
			else
			{
				BMP280_values_trim[index].store_type_us = (uint16_t) ( ( ((uint16_t)buffer[1])<<8) | ( (uint16_t)buffer[0]) );
			}
		}
	}
}

void Getpress_conf(void)
{
	uint8_t index;
	uint8_t buffer[2];

	for (index = dig_t1; index <= dig_t3; index++)
	{
		ReadI2C_BMP280_Calib(index,buffer);
		if( False == BMP280_State.Error   )
		{
			if( 1 == BMP280_values_trim[index].type_dat )
			{
				BMP280_values_trim[index].store_type_s = (int16_t) ( ( ((int16_t)buffer[1])<<8) | ( (int16_t)buffer[0]) );
			}
			else
			{
				BMP280_values_trim[index].store_type_us = (uint16_t) ( ( ((uint16_t)buffer[1])<<8) | ( (uint16_t)buffer[0]) );
			}
		}
	}
}


extern int32_t	BMP280_Read_Temperature(void)
{
	int32_t Ret_Temperature;
	int32_t BMP_280_TEMP;
	uint8_t buff[3];
	uint8_t index;


	/*var for used formula of datasheet*/
	int32_t var1,var2;

	GetAll_Configuration();

	for (index = 0; index < 3; index++)
	{
		ReadI2C_BMP280(CMD_Read_Temperatur[index], &buff[index]);
	}

	BMP_280_TEMP = (( ( (int32_t)buff[2]) >>4) ) | ( (int32_t)buff[1] << 4) | ( (int32_t)buff[0] <<12 );



	var1 = ((((BMP_280_TEMP>>3) - ((int32_t)BMP280_values_trim[dig_t1].store_type_us<<1))) * ((int32_t)BMP280_values_trim[dig_t2].store_type_s)) >> 11;
	var2 = (((((BMP_280_TEMP>>4) - ((int32_t)BMP280_values_trim[dig_t1].store_type_us)) * ((BMP_280_TEMP>>4) - ((int32_t)BMP280_values_trim[dig_t1].store_type_us))) >> 12) * ((int32_t)BMP280_values_trim[dig_t3].store_type_s)) >> 14;
	bmp280_tfine = var1 + var2;
	Ret_Temperature = (bmp280_tfine * 5 + 128) >> 8;

	return Ret_Temperature;
}

extern uint32_t	BMP280_Read_pression(void)
{

	uint8_t buff[8];
	int32_t BMP_280_PRESS;
	uint8_t index;

	for (index = 0; index < 3; index++)
	{
		ReadI2C_BMP280(CMD_Read_press[index], &buff[index]);
	}

	BMP_280_PRESS = (( ( (int32_t)buff[2]) >>4) ) | ( (int32_t)buff[1] << 4) | ((int32_t)buff[0]<<12);

	int32_t var1, var2;
	uint32_t p;
	var1 = (((int32_t)bmp280_tfine)>>1) - (int32_t)64000;
	var2 = (((var1>>2) * (var1>>2)) >> 11 ) * ((int32_t)BMP280_values_trim[dig_p6].store_type_s);
	var2 = var2 + ((var1*((int32_t)BMP280_values_trim[dig_p5].store_type_s))<<1);
	var2 = (var2>>2)+(((int32_t)BMP280_values_trim[dig_p4].store_type_s)<<16);
	var1 = (((BMP280_values_trim[dig_p3].store_type_s * (((var1>>2) * (var1>>2)) >> 13 )) >> 3) + ((((int32_t)BMP280_values_trim[dig_p2].store_type_s) * var1)>>1))>>18;
	var1 =((((32768+var1))*((int32_t)BMP280_values_trim[dig_p1].store_type_us))>>15);
	if (var1 == 0)
	{
	return 0; // avoid exception caused by division by zero
	}
	p = (((uint32_t)(((int32_t)1048576)-BMP_280_PRESS)-(var2>>12)))*3125;
	if (p < 0x80000000)
	{
	p = (p << 1) / ((uint32_t)var1);
	}
	else
	{
	p = (p / (uint32_t)var1) * 2;
	}
	var1 = (((int32_t)BMP280_values_trim[dig_p9].store_type_s) * ((int32_t)(((p>>3) * (p>>3))>>13)))>>12;
	var2 = (((int32_t)(p>>2)) * ((int32_t)BMP280_values_trim[dig_p8].store_type_s))>>13;
	p = (uint32_t)((int32_t)p + ((var1 + var2 + BMP280_values_trim[dig_p7].store_type_s) >> 4));

	return p;

}

