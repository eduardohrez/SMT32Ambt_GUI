################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User_lib/Test_Libs/Test_Libs.c 

OBJS += \
./User_lib/Test_Libs/Test_Libs.o 

C_DEPS += \
./User_lib/Test_Libs/Test_Libs.d 


# Each subdirectory must supply rules for building sources it contributes
User_lib/Test_Libs/%.o User_lib/Test_Libs/%.su User_lib/Test_Libs/%.cyclo: ../User_lib/Test_Libs/%.c User_lib/Test_Libs/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-User_lib-2f-Test_Libs

clean-User_lib-2f-Test_Libs:
	-$(RM) ./User_lib/Test_Libs/Test_Libs.cyclo ./User_lib/Test_Libs/Test_Libs.d ./User_lib/Test_Libs/Test_Libs.o ./User_lib/Test_Libs/Test_Libs.su

.PHONY: clean-User_lib-2f-Test_Libs

