################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LBM/smtc_hal_u5/smtc_hal_flash.c \
../LBM/smtc_hal_u5/smtc_hal_gpio.c \
../LBM/smtc_hal_u5/smtc_hal_libc_stub.c \
../LBM/smtc_hal_u5/smtc_hal_lp_timer.c \
../LBM/smtc_hal_u5/smtc_hal_mcu.c \
../LBM/smtc_hal_u5/smtc_hal_rng.c \
../LBM/smtc_hal_u5/smtc_hal_rtc.c \
../LBM/smtc_hal_u5/smtc_hal_spi.c \
../LBM/smtc_hal_u5/smtc_hal_trace.c \
../LBM/smtc_hal_u5/smtc_hal_uart.c \
../LBM/smtc_hal_u5/smtc_hal_watchdog.c 

OBJS += \
./LBM/smtc_hal_u5/smtc_hal_flash.o \
./LBM/smtc_hal_u5/smtc_hal_gpio.o \
./LBM/smtc_hal_u5/smtc_hal_libc_stub.o \
./LBM/smtc_hal_u5/smtc_hal_lp_timer.o \
./LBM/smtc_hal_u5/smtc_hal_mcu.o \
./LBM/smtc_hal_u5/smtc_hal_rng.o \
./LBM/smtc_hal_u5/smtc_hal_rtc.o \
./LBM/smtc_hal_u5/smtc_hal_spi.o \
./LBM/smtc_hal_u5/smtc_hal_trace.o \
./LBM/smtc_hal_u5/smtc_hal_uart.o \
./LBM/smtc_hal_u5/smtc_hal_watchdog.o 

C_DEPS += \
./LBM/smtc_hal_u5/smtc_hal_flash.d \
./LBM/smtc_hal_u5/smtc_hal_gpio.d \
./LBM/smtc_hal_u5/smtc_hal_libc_stub.d \
./LBM/smtc_hal_u5/smtc_hal_lp_timer.d \
./LBM/smtc_hal_u5/smtc_hal_mcu.d \
./LBM/smtc_hal_u5/smtc_hal_rng.d \
./LBM/smtc_hal_u5/smtc_hal_rtc.d \
./LBM/smtc_hal_u5/smtc_hal_spi.d \
./LBM/smtc_hal_u5/smtc_hal_trace.d \
./LBM/smtc_hal_u5/smtc_hal_uart.d \
./LBM/smtc_hal_u5/smtc_hal_watchdog.d 


# Each subdirectory must supply rules for building sources it contributes
LBM/smtc_hal_u5/%.o LBM/smtc_hal_u5/%.su LBM/smtc_hal_u5/%.cyclo: ../LBM/smtc_hal_u5/%.c LBM/smtc_hal_u5/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DSX126X -DSX1262 -DRP2_103 -DCRYPTO=SOFT -DSTM32U545xx -DUSE_HAL_DRIVER -DMODEM_HAL_DBG_TRACE=1 -DNUMBER_OF_STACKS=1 -DDEBUG -DADD_CLASS_A -DADD_RELAY_TX -DADD_RELAY_RX -DMATHIAS_DEVICE -DREGION_US_915 -DADD_CSMA -DALLOW_CSMA -DUSE_RELAY_TX -c -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" @"LBM/smtc_hal_u5/smtc_hal_flash.c_includes.args"

clean: clean-LBM-2f-smtc_hal_u5

clean-LBM-2f-smtc_hal_u5:
	-$(RM) ./LBM/smtc_hal_u5/smtc_hal_flash.cyclo ./LBM/smtc_hal_u5/smtc_hal_flash.d ./LBM/smtc_hal_u5/smtc_hal_flash.o ./LBM/smtc_hal_u5/smtc_hal_flash.su ./LBM/smtc_hal_u5/smtc_hal_gpio.cyclo ./LBM/smtc_hal_u5/smtc_hal_gpio.d ./LBM/smtc_hal_u5/smtc_hal_gpio.o ./LBM/smtc_hal_u5/smtc_hal_gpio.su ./LBM/smtc_hal_u5/smtc_hal_libc_stub.cyclo ./LBM/smtc_hal_u5/smtc_hal_libc_stub.d ./LBM/smtc_hal_u5/smtc_hal_libc_stub.o ./LBM/smtc_hal_u5/smtc_hal_libc_stub.su ./LBM/smtc_hal_u5/smtc_hal_lp_timer.cyclo ./LBM/smtc_hal_u5/smtc_hal_lp_timer.d ./LBM/smtc_hal_u5/smtc_hal_lp_timer.o ./LBM/smtc_hal_u5/smtc_hal_lp_timer.su ./LBM/smtc_hal_u5/smtc_hal_mcu.cyclo ./LBM/smtc_hal_u5/smtc_hal_mcu.d ./LBM/smtc_hal_u5/smtc_hal_mcu.o ./LBM/smtc_hal_u5/smtc_hal_mcu.su ./LBM/smtc_hal_u5/smtc_hal_rng.cyclo ./LBM/smtc_hal_u5/smtc_hal_rng.d ./LBM/smtc_hal_u5/smtc_hal_rng.o ./LBM/smtc_hal_u5/smtc_hal_rng.su ./LBM/smtc_hal_u5/smtc_hal_rtc.cyclo ./LBM/smtc_hal_u5/smtc_hal_rtc.d ./LBM/smtc_hal_u5/smtc_hal_rtc.o ./LBM/smtc_hal_u5/smtc_hal_rtc.su ./LBM/smtc_hal_u5/smtc_hal_spi.cyclo ./LBM/smtc_hal_u5/smtc_hal_spi.d ./LBM/smtc_hal_u5/smtc_hal_spi.o ./LBM/smtc_hal_u5/smtc_hal_spi.su ./LBM/smtc_hal_u5/smtc_hal_trace.cyclo ./LBM/smtc_hal_u5/smtc_hal_trace.d ./LBM/smtc_hal_u5/smtc_hal_trace.o ./LBM/smtc_hal_u5/smtc_hal_trace.su ./LBM/smtc_hal_u5/smtc_hal_uart.cyclo ./LBM/smtc_hal_u5/smtc_hal_uart.d ./LBM/smtc_hal_u5/smtc_hal_uart.o ./LBM/smtc_hal_u5/smtc_hal_uart.su ./LBM/smtc_hal_u5/smtc_hal_watchdog.cyclo ./LBM/smtc_hal_u5/smtc_hal_watchdog.d ./LBM/smtc_hal_u5/smtc_hal_watchdog.o ./LBM/smtc_hal_u5/smtc_hal_watchdog.su

.PHONY: clean-LBM-2f-smtc_hal_u5

