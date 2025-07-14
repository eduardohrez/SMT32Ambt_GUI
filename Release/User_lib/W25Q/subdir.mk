################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User_lib/W25Q/Memory_HandleW25.c \
../User_lib/W25Q/W25Q.c 

OBJS += \
./User_lib/W25Q/Memory_HandleW25.o \
./User_lib/W25Q/W25Q.o 

C_DEPS += \
./User_lib/W25Q/Memory_HandleW25.d \
./User_lib/W25Q/W25Q.d 


# Each subdirectory must supply rules for building sources it contributes
User_lib/W25Q/%.o User_lib/W25Q/%.su User_lib/W25Q/%.cyclo: ../User_lib/W25Q/%.c User_lib/W25Q/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-User_lib-2f-W25Q

clean-User_lib-2f-W25Q:
	-$(RM) ./User_lib/W25Q/Memory_HandleW25.cyclo ./User_lib/W25Q/Memory_HandleW25.d ./User_lib/W25Q/Memory_HandleW25.o ./User_lib/W25Q/Memory_HandleW25.su ./User_lib/W25Q/W25Q.cyclo ./User_lib/W25Q/W25Q.d ./User_lib/W25Q/W25Q.o ./User_lib/W25Q/W25Q.su

.PHONY: clean-User_lib-2f-W25Q

