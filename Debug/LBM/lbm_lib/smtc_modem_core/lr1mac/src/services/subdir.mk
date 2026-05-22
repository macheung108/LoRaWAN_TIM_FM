################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.c \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lbt.c \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lora_cad_bt.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.o \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lbt.o \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lora_cad_bt.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.d \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lbt.d \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lora_cad_bt.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/%.o LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/%.su LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/%.c LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-services

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-services:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_duty_cycle.su ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lbt.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lbt.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lbt.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lbt.su ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lora_cad_bt.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lora_cad_bt.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lora_cad_bt.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_lora_cad_bt.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-services

