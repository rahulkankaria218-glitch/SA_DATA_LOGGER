################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CUSTOM_DRIVE/SIM_MODULE/sim.c 

OBJS += \
./CUSTOM_DRIVE/SIM_MODULE/sim.o 

C_DEPS += \
./CUSTOM_DRIVE/SIM_MODULE/sim.d 


# Each subdirectory must supply rules for building sources it contributes
CUSTOM_DRIVE/SIM_MODULE/%.o CUSTOM_DRIVE/SIM_MODULE/%.su CUSTOM_DRIVE/SIM_MODULE/%.cyclo: ../CUSTOM_DRIVE/SIM_MODULE/%.c CUSTOM_DRIVE/SIM_MODULE/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F756xx -c -I../Core/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-CUSTOM_DRIVE-2f-SIM_MODULE

clean-CUSTOM_DRIVE-2f-SIM_MODULE:
	-$(RM) ./CUSTOM_DRIVE/SIM_MODULE/sim.cyclo ./CUSTOM_DRIVE/SIM_MODULE/sim.d ./CUSTOM_DRIVE/SIM_MODULE/sim.o ./CUSTOM_DRIVE/SIM_MODULE/sim.su

.PHONY: clean-CUSTOM_DRIVE-2f-SIM_MODULE

