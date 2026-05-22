################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.c \
../LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_tx_service.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.o \
./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_tx_service.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.d \
./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_tx_service.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/%.o LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/%.su LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/%.c LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_services-2f-relay_service

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_services-2f-relay_service:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.cyclo ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.d ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.o ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_rx_service.su ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_tx_service.cyclo ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_tx_service.d ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_tx_service.o ./LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/lorawan_relay_tx_service.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_services-2f-relay_service

