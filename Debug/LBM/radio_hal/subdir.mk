################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/radio_hal/radio_utilities.c \
../LBM/radio_hal/ral_sx126x_bsp.c \
../LBM/radio_hal/sx126x_hal.c 

OBJS += \
./LBM/radio_hal/radio_utilities.o \
./LBM/radio_hal/ral_sx126x_bsp.o \
./LBM/radio_hal/sx126x_hal.o 

C_DEPS += \
./LBM/radio_hal/radio_utilities.d \
./LBM/radio_hal/ral_sx126x_bsp.d \
./LBM/radio_hal/sx126x_hal.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/radio_hal/%.o LBM/radio_hal/%.su LBM/radio_hal/%.cyclo: ../LBM/radio_hal/%.c LBM/radio_hal/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/radio_hal/radio_utilities.c_includes.args"

clean: clean-LBM-2f-radio_hal

clean-LBM-2f-radio_hal:
	-$(RM) ./LBM/radio_hal/radio_utilities.cyclo ./LBM/radio_hal/radio_utilities.d ./LBM/radio_hal/radio_utilities.o ./LBM/radio_hal/radio_utilities.su ./LBM/radio_hal/ral_sx126x_bsp.cyclo ./LBM/radio_hal/ral_sx126x_bsp.d ./LBM/radio_hal/ral_sx126x_bsp.o ./LBM/radio_hal/ral_sx126x_bsp.su ./LBM/radio_hal/sx126x_hal.cyclo ./LBM/radio_hal/sx126x_hal.d ./LBM/radio_hal/sx126x_hal.o ./LBM/radio_hal/sx126x_hal.su

.PHONY: clean-LBM-2f-radio_hal

