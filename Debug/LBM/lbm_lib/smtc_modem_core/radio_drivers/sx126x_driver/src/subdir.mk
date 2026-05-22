################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.c \
../LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x.c \
../LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_bpsk.c \
../LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_driver_version.c \
../LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_lr_fhss.c 

OBJS += \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.o \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x.o \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_bpsk.o \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_driver_version.o \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_lr_fhss.o 

C_DEPS += \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.d \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x.d \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_bpsk.d \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_driver_version.d \
./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_lr_fhss.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/%.o LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/%.su LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/%.cyclo: ../LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/%.c LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.c_includes.args"

clean: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-radio_drivers-2f-sx126x_driver-2f-src

clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-radio_drivers-2f-sx126x_driver-2f-src:
	-$(RM) ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.cyclo ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.d ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.o ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/lr_fhss_mac.su ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x.cyclo ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x.d ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x.o ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x.su ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_bpsk.cyclo ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_bpsk.d ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_bpsk.o ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_bpsk.su ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_driver_version.cyclo ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_driver_version.d ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_driver_version.o ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_driver_version.su ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_lr_fhss.cyclo ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_lr_fhss.d ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_lr_fhss.o ./LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/sx126x_lr_fhss.su

.PHONY: clean-LBM-2f-lbm_lib-2f-smtc_modem_core-2f-radio_drivers-2f-sx126x_driver-2f-src

