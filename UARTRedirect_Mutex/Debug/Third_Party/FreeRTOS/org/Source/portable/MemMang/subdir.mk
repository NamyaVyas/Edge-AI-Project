################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Third_Party/FreeRTOS/org/Source/portable/MemMang/heap_4.c 

OBJS += \
./Third_Party/FreeRTOS/org/Source/portable/MemMang/heap_4.o 

C_DEPS += \
./Third_Party/FreeRTOS/org/Source/portable/MemMang/heap_4.d 


# Each subdirectory must supply rules for building sources it contributes
Third_Party/FreeRTOS/org/Source/portable/MemMang/%.o Third_Party/FreeRTOS/org/Source/portable/MemMang/%.su Third_Party/FreeRTOS/org/Source/portable/MemMang/%.cyclo: ../Third_Party/FreeRTOS/org/Source/portable/MemMang/%.c Third_Party/FreeRTOS/org/Source/portable/MemMang/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F429xx -c -I../Core/Inc -I"C:/Users/Namya/STM32CubeIDE/workspace_1.14.3/UARTRedirect_Mutex/Third_Party/FreeRTOS/org/Source/portable/GCC/ARM_CM4F" -I"C:/Users/Namya/STM32CubeIDE/workspace_1.14.3/UARTRedirect_Mutex/Third_Party/FreeRTOS/org/Source/include" -I"C:/Users/Namya/STM32CubeIDE/workspace_1.14.3/UARTRedirect_Mutex/config" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Third_Party-2f-FreeRTOS-2f-org-2f-Source-2f-portable-2f-MemMang

clean-Third_Party-2f-FreeRTOS-2f-org-2f-Source-2f-portable-2f-MemMang:
	-$(RM) ./Third_Party/FreeRTOS/org/Source/portable/MemMang/heap_4.cyclo ./Third_Party/FreeRTOS/org/Source/portable/MemMang/heap_4.d ./Third_Party/FreeRTOS/org/Source/portable/MemMang/heap_4.o ./Third_Party/FreeRTOS/org/Source/portable/MemMang/heap_4.su

.PHONY: clean-Third_Party-2f-FreeRTOS-2f-org-2f-Source-2f-portable-2f-MemMang

