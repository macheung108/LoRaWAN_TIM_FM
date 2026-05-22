################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.c \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_real.c \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio.c \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio_ral.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.o \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_real.o \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio.o \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio_ral.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.d \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_real.d \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio.d \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio_ral.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/%.o LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/%.su LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/%.c LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-relay-2f-common

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-relay-2f-common:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_mac_parser.su ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_real.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_real.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_real.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/relay_real.su ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio.su ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio_ral.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio_ral.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio_ral.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/wake_on_radio_ral.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-relay-2f-common

