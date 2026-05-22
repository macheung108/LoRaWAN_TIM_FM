################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/%.o LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/%.su LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/%.c LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_services-2f-beacon_tx_service

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_services-2f-beacon_tx_service:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.cyclo ./LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.d ./LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.o ./LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/lorawan_beacon_tx_service_example.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-modem_services-2f-beacon_tx_service

