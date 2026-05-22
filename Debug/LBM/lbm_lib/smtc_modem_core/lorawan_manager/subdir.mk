################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.c \
../LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_dwn_ack_management.c \
../LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_join_management.c \
../LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_send_management.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.o \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_dwn_ack_management.o \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_join_management.o \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_send_management.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.d \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_dwn_ack_management.d \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_join_management.d \
./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_send_management.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/lorawan_manager/%.o LBM/lbm_lib/smtc_modem_core/lorawan_manager/%.su LBM/lbm_lib/smtc_modem_core/lorawan_manager/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/lorawan_manager/%.c LBM/lbm_lib/smtc_modem_core/lorawan_manager/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lorawan_manager

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lorawan_manager:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.cyclo ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.d ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.o ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_cid_request_management.su ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_dwn_ack_management.cyclo ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_dwn_ack_management.d ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_dwn_ack_management.o ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_dwn_ack_management.su ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_join_management.cyclo ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_join_management.d ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_join_management.o ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_join_management.su ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_send_management.cyclo ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_send_management.d ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_send_management.o ./LBM/lbm_lib/smtc_modem_core/lorawan_manager/lorawan_send_management.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-lorawan_manager

