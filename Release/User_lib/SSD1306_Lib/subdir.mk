################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User_lib/SSD1306_Lib/SSD1306_Graphics.c \
../User_lib/SSD1306_Lib/SSD1306_IMG_CNG.c \
../User_lib/SSD1306_Lib/SSD1306_lib.c 

OBJS += \
./User_lib/SSD1306_Lib/SSD1306_Graphics.o \
./User_lib/SSD1306_Lib/SSD1306_IMG_CNG.o \
./User_lib/SSD1306_Lib/SSD1306_lib.o 

C_DEPS += \
./User_lib/SSD1306_Lib/SSD1306_Graphics.d \
./User_lib/SSD1306_Lib/SSD1306_IMG_CNG.d \
./User_lib/SSD1306_Lib/SSD1306_lib.d 


# Each subdirectory must supply rules for building sources it contributes
User_lib/SSD1306_Lib/%.o User_lib/SSD1306_Lib/%.su User_lib/SSD1306_Lib/%.cyclo: ../User_lib/SSD1306_Lib/%.c User_lib/SSD1306_Lib/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-User_lib-2f-SSD1306_Lib

clean-User_lib-2f-SSD1306_Lib:
	-$(RM) ./User_lib/SSD1306_Lib/SSD1306_Graphics.cyclo ./User_lib/SSD1306_Lib/SSD1306_Graphics.d ./User_lib/SSD1306_Lib/SSD1306_Graphics.o ./User_lib/SSD1306_Lib/SSD1306_Graphics.su ./User_lib/SSD1306_Lib/SSD1306_IMG_CNG.cyclo ./User_lib/SSD1306_Lib/SSD1306_IMG_CNG.d ./User_lib/SSD1306_Lib/SSD1306_IMG_CNG.o ./User_lib/SSD1306_Lib/SSD1306_IMG_CNG.su ./User_lib/SSD1306_Lib/SSD1306_lib.cyclo ./User_lib/SSD1306_Lib/SSD1306_lib.d ./User_lib/SSD1306_Lib/SSD1306_lib.o ./User_lib/SSD1306_Lib/SSD1306_lib.su

.PHONY: clean-User_lib-2f-SSD1306_Lib

