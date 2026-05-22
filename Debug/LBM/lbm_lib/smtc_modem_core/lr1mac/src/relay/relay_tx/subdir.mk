################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.c \
../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx_mac_parser.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.o \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx_mac_parser.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.d \
./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx_mac_parser.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/%.o LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/%.su LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/%.c LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-relay-2f-relay_tx

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-relay-2f-relay_tx:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx.su ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx_mac_parser.cyclo ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx_mac_parser.d ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx_mac_parser.o ./LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/relay_tx_mac_parser.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lr1mac-2f-src-2f-relay-2f-relay_tx

