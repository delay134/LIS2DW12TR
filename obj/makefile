################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/subdir.mk
-include device/lis2dw12tr/subdir.mk
-include StdPeriphDriver/subdir.mk
-include Startup/subdir.mk
-include RVMSIS/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
LIS2DW12TR.hex \

SECONDARY_LIST += \
LIS2DW12TR.lst \

SECONDARY_SIZE += \
LIS2DW12TR.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: LIS2DW12TR.elf secondary-outputs

# Tool invocations
LIS2DW12TR.elf: $(OBJS) $(USER_OBJS_ESCAPE)
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -T "z:\xingyu_hu\test\LIS2DW12TR\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -L"z:\xingyu_hu\test\LIS2DW12TR" -L"z:\xingyu_hu\test\LIS2DW12TR\StdPeriphDriver" -Xlinker --print-memory-usage -Wl,-Map,"LIS2DW12TR.map" --specs=nano.specs --specs=nosys.specs -o "LIS2DW12TR.elf" $(OBJS) $(LIBS)
LIS2DW12TR.hex: LIS2DW12TR.elf
	@	riscv-none-embed-objcopy -O ihex "LIS2DW12TR.elf" "LIS2DW12TR.hex"
LIS2DW12TR.lst: LIS2DW12TR.elf
	@	riscv-none-embed-objdump --source --all-headers --demangle --line-numbers --wide "LIS2DW12TR.elf" > "LIS2DW12TR.lst"
LIS2DW12TR.siz: LIS2DW12TR.elf
	riscv-none-embed-size --format=berkeley "LIS2DW12TR.elf"

# Other Targets
clean:
	-$(RM) $(DIR_OBJS) $(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE) LIS2DW12TR.elf
	-$(RM) $(DIR_EXPANDS) $(CALLGRAPH_DOT)
	-$(RM) $(DIR_DEPS)
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets