/*
 * ATH20_Lib.c
 *
 *  Created on: Apr 20, 2025
 *      Author: eduar
 */

#include "ATH20_Lib.h"
#include "GLB_User_Defines.h"
#include "i2c_base.h"


/*Defines used in file*/
#define StatusByteMask	((uint8_t)0x88)
#define StatusBussy		((uint8_t)0x80)
#define StatusCali		((uint8_t)0x08)
/*Positions of data*/
#define ATH21Statepos	((uint8_t)0)
#define ATH21HumidPos	((uint8_t)1)
#define ATH21TempPos	((uint8_t)3)
#define ATH21CRCPos		((uint8_t)6)

#define TimetoCalibrate	((uint16_t)100) /*100 ms*/
#define TimetoTriggerMeas	((uint16_t)10) /*10 ms*/
#define TimetoMeasure		((uint16_t)80) /*80 ms*/

/*Commands used*/


/*Type defines*/
typedef struct CommandsAttributes
{
	uint8_t *CommandBuffer;
	uint8_t sizeComand;
	bool IsWrite;
	uint8_t SpectValue;
}ATH20_CMDAttributes;

typedef struct Init_Phases
{
	ATH20_CMDAttributes CMD_Atb;
	uint16_t TimeWaitNex;

}ATH20_Init_Phases;

typedef struct funtPointer
{
	bool (*funct)(void);

}ATH20_Funct;

typedef struct ATHMeasure
{
	uint32_t Temp;
	uint32_t Hum;

}ATH20MeasureRAW;

typedef enum PhasesATH
{
	Calibration = PRJ_u8_ZERO,
	MeasureTrigger,
	Measure,
}ATH20Phases;

/*Defines arrays Initialize*/
const uint8_t InitializeCmd[] = {0x08, 0x00};
const uint8_t TriggerMeasure[] = {0x33,0x00};

/*Structures for phases*/
ATH20_CMDAttributes IniCMD_Attrbt =
{
		InitializeCmd,GLB_Usr_Array_Size_uint8(InitializeCmd),PRJ_b_FALSE,PRJ_u8_ZERO
};


/*Variables for file*/
uint16_t CounterCalibrated;
bool CalibratedFinish;
ATH20MeasureRAW ATH20RAWData;
ATH20Phases ATH20Phase;

/*Functions declarations*/
static void InitVariables(void);
static ErrorStatus Read_ATH20(uint8_t Register,uint8_t *Buffer,uint8_t Size,bool SetRegister);
static ErrorStatus Write_ATH20(uint8_t Register,uint8_t *Buffer,uint8_t Size);
static ErrorStatus ReadMeasureATH20(ATH20MeasureRAW *ReadTEMPHUM);
static ErrorStatus TriggerMeasurment(void);
static uint8_t ATH20_Verf_Calib(void);
static uint32_t GetTemp(ATH20MeasureRAW ConvertTemp);
static uint32_t GetHum(ATH20MeasureRAW ConvertHum);

/*Funct implementation*/

bool ATH20_Init(void)
{
	bool RetStatus = PRJ_b_TRUE;
	InitVariables();
#ifdef ATH20
	ErrorStatus Init_Status = ERROR;
	if(Write_ATH20(Init_Register,InitializeCmd, GLB_Usr_Array_Size_uint8(InitializeCmd)) != SUCCESS )
	{
		RetStatus = PRJ_b_FALSE;
	}
#endif
	return RetStatus;
}

static void InitVariables(void)
{
	CounterCalibrated = PRJ_u8_ZERO;
	CalibratedFinish = PRJ_b_FALSE;
	ATH20Phase = Calibration;
	ATH20RAWData.Hum = PRJ_u8_ZERO;
	ATH20RAWData.Temp = PRJ_u8_ZERO;
}


static ErrorStatus Read_ATH20(uint8_t Register,uint8_t *Buffer,uint8_t Size,bool SetRegister)
{
	ErrorStatus Read_Status = ERROR;
	if(Buffer != NULL)
	{
		if(SetRegister)
		{
			if(I2C_BaseWrite(ATH20_Addres,&Register,PRJ_u8_ONE) == SUCCESS)
			{
				Read_Status = I2C_BaseRead(ATH20_Addres,Buffer,Size);
			}
		}
		else
		{
			Read_Status = I2C_BaseRead(ATH20_Addres,Buffer,Size);
		}
	}
	return Read_Status;
}

static ErrorStatus Write_ATH20(uint8_t Register,uint8_t *Buffer,uint8_t Size)
{
	uint8_t Write_Buffer[Size + PRJ_u8_ONE];
	uint8_t index;
	ErrorStatus Write_Stat = ERROR;

	if(Buffer != NULL)
	{
		Write_Buffer[PRJ_u8_ZERO] = Register;
		for (index = PRJ_u8_ZERO; index < (Size + PRJ_u8_ONE); index++)
		{
			Write_Stat = I2C_BaseWrite(ATH20_Addres,Write_Buffer,(Size + PRJ_u8_ONE));
		}
	}
	return Write_Stat;
}



static uint8_t ATH20_Verf_Calib(void)
{
	uint8_t Stat_Ret = PRJ_u8_ZERO;

	if(Read_ATH20(Status_Register,&Stat_Ret,PRJ_u8_ONE, PRJ_b_TRUE) != SUCCESS )
	{
		Stat_Ret = PRJ_u8_ONES;
	}
	return Stat_Ret;
}

static ErrorStatus TriggerMeasurment(void)
{
	ErrorStatus StatusMeasure = ERROR;

	StatusMeasure = Write_ATH20(TrgMeasure_Register,TriggerMeasure,GLB_Usr_Array_Size_uint8(TriggerMeasure));

	return StatusMeasure;
}

static ErrorStatus ReadMeasureATH20(ATH20MeasureRAW *ReadTEMPHUM)
{
	ErrorStatus I2CStat = ERROR;
	uint8_t BufferI2C[7];

	I2CStat = Read_ATH20(TrgMeasure_Register,BufferI2C,GLB_Usr_Array_Size_uint8(BufferI2C),PRJ_b_FALSE);

	ReadTEMPHUM->Temp = (BufferI2C[ATH21TempPos] & 0x0F) | (BufferI2C[ATH21TempPos + 1 ] <<4) | (BufferI2C[ATH21TempPos + 2 ] << 12);
	ReadTEMPHUM->Hum =  (BufferI2C[ATH21HumidPos] & 0xFF) | (BufferI2C[ATH21HumidPos + 1 ] <<8) | (((BufferI2C[ATH21HumidPos + 2 ] >>4)& 0X0F )<< 16);

	return I2CStat;
}


extern void ATH20_Run(void)
{
	uint8_t CalibrationStat;

	switch (ATH20Phase)
	{
		case Calibration:
			if( CounterCalibrated >= TimetoCalibrate )
			{
				CalibrationStat = PRJ_u8_ZERO;
				CalibrationStat = ATH20_Verf_Calib();
				if( ((CalibrationStat & StatusCali) == StatusCali ) && ((CalibrationStat & StatusBussy) == PRJ_u8_ZERO ) )
				{
					CalibratedFinish = PRJ_b_TRUE;
					CounterCalibrated = PRJ_u8_ZERO;
					ATH20Phase = MeasureTrigger;
				}
				else
				{
					CounterCalibrated = PRJ_u8_ZERO;
				}
			}
		break;

		case MeasureTrigger:

			if(CounterCalibrated >= TimetoTriggerMeas)
			{
				if( TriggerMeasurment() == SUCCESS)
				{
					ATH20Phase = Measure;
					CounterCalibrated = PRJ_u8_ZERO;
				}
			}
		break;

		case Measure:

			if(CounterCalibrated >= TimetoMeasure)
			{
				if( ReadMeasureATH20(&ATH20RAWData) == SUCCESS)
				{
					ATH20Phase = MeasureTrigger;
					CounterCalibrated = PRJ_u8_ZERO;
				}
			}

		break;
		default:
			break;
	}
	CounterCalibrated++;
}
