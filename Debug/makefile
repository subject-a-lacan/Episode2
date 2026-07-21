################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

CG_TOOL_ROOT := D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS

GEN_OPTS__FLAG := @"./device.opt" 
GEN_CMDS__FLAG := -Wl,-l"./device_linker.cmd" 

ORDERED_OBJS += \
"./delay.o" \
"./empty.o" \
"./ti_msp_dl_config.o" \
"./startup_mspm0g350x_ticlang.o" \
"./lora.o" \
"./uart.o" \
"./User/Device/button.o" \
"./User/Device/buzzer.o" \
"./User/Device/device_test.o" \
"./User/Device/led.o" \
"./User/It/timer_it.o" \
"./User/Motor/servo.o" \
"./User/Motor/wheel.o" \
"./User/Sensor/gw_analogue.o" \
"./User/Sensor/gy901.o" \
"./User/Status/Defect.o" \
"./User/Status/status.o" \
"./User/Tool/array.o" \
"./User/Tool/pid.o" \
"./User/Yuntai/Emm_v5.o" \
"./User/Yuntai/datou.o" \
"./User/Yuntai/yuntai.o" \
$(GEN_CMDS__FLAG) \
-Wl,-ldevice.cmd.genlibs \
-Wl,-llibc.a \

-include ../makefile.init

RM := DEL /F
RMDIR := RMDIR /S/Q

# All of the sources participating in the build are defined here
-include sources.mk
-include subdir_vars.mk
-include User/Device/subdir_vars.mk
-include User/It/subdir_vars.mk
-include User/Motor/subdir_vars.mk
-include User/Sensor/subdir_vars.mk
-include User/Status/subdir_vars.mk
-include User/Tool/subdir_vars.mk
-include User/Yuntai/subdir_vars.mk
-include subdir_rules.mk
-include User/Device/subdir_rules.mk
-include User/It/subdir_rules.mk
-include User/Motor/subdir_rules.mk
-include User/Sensor/subdir_rules.mk
-include User/Status/subdir_rules.mk
-include User/Tool/subdir_rules.mk
-include User/Yuntai/subdir_rules.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C55_DEPS)),)
-include $(C55_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
ifneq ($(strip $(S67_DEPS)),)
-include $(S67_DEPS)
endif
ifneq ($(strip $(S62_DEPS)),)
-include $(S62_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(OPT_DEPS)),)
-include $(OPT_DEPS)
endif
ifneq ($(strip $(C??_DEPS)),)
-include $(C??_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(S??_DEPS)),)
-include $(S??_DEPS)
endif
ifneq ($(strip $(C64_DEPS)),)
-include $(C64_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(S64_DEPS)),)
-include $(S64_DEPS)
endif
ifneq ($(strip $(CLA_DEPS)),)
-include $(CLA_DEPS)
endif
ifneq ($(strip $(S55_DEPS)),)
-include $(S55_DEPS)
endif
ifneq ($(strip $(SV7A_DEPS)),)
-include $(SV7A_DEPS)
endif
ifneq ($(strip $(C62_DEPS)),)
-include $(C62_DEPS)
endif
ifneq ($(strip $(C67_DEPS)),)
-include $(C67_DEPS)
endif
ifneq ($(strip $(K_DEPS)),)
-include $(K_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(C43_DEPS)),)
-include $(C43_DEPS)
endif
ifneq ($(strip $(S43_DEPS)),)
-include $(S43_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
ifneq ($(strip $(SA_DEPS)),)
-include $(SA_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
EXE_OUTPUTS += \
Episode2.out 

EXE_OUTPUTS__QUOTED += \
"Episode2.out" 


# All Target
all: $(OBJS) $(GEN_CMDS)
	@$(MAKE) --no-print-directory -Onone "Episode2.out"

# Tool invocations
Episode2.out: $(OBJS) $(GEN_CMDS)
	@echo 'Arm Linker - building target: "$@"'
	"D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -gdwarf-3 -Wall -Wl,-m"Episode2.map" -Wl,-i"C:/TI/mspm0_sdk_2_10_00_04/source" -Wl,-i"C:/Users/19355/workspace_ccstheia/Episode2" -Wl,-i"C:/Users/19355/workspace_ccstheia/Episode2/Debug/syscfg" -Wl,-i"D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/lib" -Wl,--diag_wrap=off -Wl,--display_error_number -Wl,--warn_sections -Wl,--xml_link_info="Episode2_linkInfo.xml" -Wl,--rom_model -o "Episode2.out" $(ORDERED_OBJS)
	@echo 'Finished building target: "$@"'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(GEN_MISC_FILES__QUOTED)$(GEN_FILES__QUOTED)$(EXE_OUTPUTS__QUOTED)
	-$(RM) "delay.o" "empty.o" "ti_msp_dl_config.o" "startup_mspm0g350x_ticlang.o" "lora.o" "uart.o" "User\Device\button.o" "User\Device\buzzer.o" "User\Device\device_test.o" "User\Device\led.o" "User\It\timer_it.o" "User\Motor\servo.o" "User\Motor\wheel.o" "User\Sensor\gw_analogue.o" "User\Sensor\gy901.o" "User\Status\Defect.o" "User\Status\status.o" "User\Tool\array.o" "User\Tool\pid.o" "User\Yuntai\Emm_v5.o" "User\Yuntai\datou.o" "User\Yuntai\yuntai.o" 
	-$(RM) "delay.d" "empty.d" "ti_msp_dl_config.d" "startup_mspm0g350x_ticlang.d" "lora.d" "uart.d" "User\Device\button.d" "User\Device\buzzer.d" "User\Device\device_test.d" "User\Device\led.d" "User\It\timer_it.d" "User\Motor\servo.d" "User\Motor\wheel.d" "User\Sensor\gw_analogue.d" "User\Sensor\gy901.d" "User\Status\Defect.d" "User\Status\status.d" "User\Tool\array.d" "User\Tool\pid.d" "User\Yuntai\Emm_v5.d" "User\Yuntai\datou.d" "User\Yuntai\yuntai.d" 
	-@echo ' '

.PHONY: all clean dependents
.SECONDARY:

-include ../makefile.targets

