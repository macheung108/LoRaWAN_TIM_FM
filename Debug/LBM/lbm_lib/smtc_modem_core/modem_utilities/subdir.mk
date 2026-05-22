################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.c \
../LBM/lbm_lib/smtc_modem_core/modem_utilities/fifo_ctrl.c \
../LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_core.c \
../LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_event_utilities.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.o \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/fifo_ctrl.o \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_core.o \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_event_utilities.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.d \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/fifo_ctrl.d \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_core.d \
./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_event_utilities.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/modem_utilities/%.o LBM/lbm_lib/smtc_modem_core/modem_utilities/%.su LBM/lbm_lib/smtc_modem_core/modem_utilities/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/modem_utilities/%.c LBM/lbm_lib/smtc_modem_core/modem_utilities/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_utilities

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_utilities:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.cyclo ./LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.d ./LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.o ./LBM/lbm_lib/smtc_modem_core/modem_utilities/circularfs.su ./LBM/lbm_lib/smtc_modem_core/modem_utilities/fifo_ctrl.cyclo ./LBM/lbm_lib/smtc_modem_core/modem_utilities/fifo_ctrl.d ./LBM/lbm_lib/smtc_modem_core/modem_utilities/fifo_ctrl.o ./LBM/lbm_lib/smtc_modem_core/modem_utilities/fifo_ctrl.su ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_core.cyclo ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_core.d ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_core.o ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_core.su ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_event_utilities.cyclo ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_event_utilities.d ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_event_utilities.o ./LBM/lbm_lib/smtc_modem_core/modem_utilities/modem_event_utilities.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_utilities

