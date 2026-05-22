################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include LBM/smtc_hal_u5/subdir.mk
-include LBM/radio_hal/subdir.mk
-include LBM/lbm_lib/smtc_modem_hal/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/smtc_ralf/src/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/smtc_ral/src/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/smtc_modem_crypto/soft_secure_element/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/smtc_modem_crypto/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/radio_planner/src/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/radio_drivers/sx126x_driver/src/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_utilities/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_supervisor/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_services/store_and_forward/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_services/service_template/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_services/relay_service/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_services/lfu_service/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_services/cloud_dm_package/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/modem_services/beacon_tx_service/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/smtc_real/src/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/smtc_multicast/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/services/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_tx/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/relay_rx/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/relay/common/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/lr1mac_class_c/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/lr1mac_class_b/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lr1mac/src/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lorawan_packages/lorawan_certification/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lorawan_manager/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/lorawan_api/subdir.mk
-include LBM/lbm_lib/smtc_modem_core/subdir.mk
-include Drivers/STM32U5xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := loraWAN_Relay_Porting_With_Sensor_ADC1
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
loraWAN_Relay_Porting_With_Sensor_ADC1.elf \

MAP_FILES += \
loraWAN_Relay_Porting_With_Sensor_ADC1.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
loraWAN_Relay_Porting_With_Sensor_ADC1.list \


# All Target
all: main-build

# Main-build Target
main-build: loraWAN_Relay_Porting_With_Sensor_ADC1.elf secondary-outputs

# Tool invocations
loraWAN_Relay_Porting_With_Sensor_ADC1.elf loraWAN_Relay_Porting_With_Sensor_ADC1.map: $(OBJS) $(USER_OBJS) C:\Users\RnD-Evteam1\STM32CubeIDE\workspace_1.19.0\loraWAN_Relay_Porting_With_Sensor_ADC1\STM32U545RETXQ_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "loraWAN_Relay_Porting_With_Sensor_ADC1.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m33 -T"C:\Users\RnD-Evteam1\STM32CubeIDE\workspace_1.19.0\loraWAN_Relay_Porting_With_Sensor_ADC1\STM32U545RETXQ_FLASH.ld" --specs=nosys.specs -Wl,-Map="loraWAN_Relay_Porting_With_Sensor_ADC1.map" -Wl,--gc-sections -static -u _printf_float --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

loraWAN_Relay_Porting_With_Sensor_ADC1.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "loraWAN_Relay_Porting_With_Sensor_ADC1.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) default.size.stdout loraWAN_Relay_Porting_With_Sensor_ADC1.elf loraWAN_Relay_Porting_With_Sensor_ADC1.list loraWAN_Relay_Porting_With_Sensor_ADC1.map
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
