################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include test_case/src/subdir.mk
-include src/subdir.mk
-include BSP/StdPeriphLib/src/subdir.mk
-include BSP/Core/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
test1.bin \

SECONDARY_MIF += \
test1.bin.mif \
test1.bin.hex \

SECONDARY_SIZE += \
test1.siz \


# All Target
all: test1.elf secondary-outputs

# Tool invocations
test1.elf: $(OBJS) $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: GNU RISC-V Cross C Linker'
	riscv32-anlogic-elf-gcc -march=rv32imaczicsr_zifencei -mabi=ilp32 -mno-save-restore -O3  -g3 -T "C:\Users\Johnyjoky\Desktop\test_platform\fd_v1.1\test1\BSP\Core\linker_ahbtcm.ld" -nostartfiles -Wl,-Map,"test1.map" -ffreestanding -mcmodel=medany -Wl,--start-group $(OBJS) $(USER_OBJS) $(LIBS) -Wl,--end-group -o "test1.elf"
	@echo 'Finished building target: $@'
	@echo ' '

test1.bin: test1.elf
	@echo 'Invoking: GNU RISC-V Cross Create Flash Image'
	riscv32-anlogic-elf-objcopy -O binary "test1.elf"  "test1.bin"
	@echo 'Finished building: $@'
	@echo ' '

test1.bin.mif: test1.bin
	@echo 'Invoking: GNU RISC-V Cross Create Memory Initial File'
	createmif.sh 32768 0 "test1.bin"
	@echo 'Finished building: $@'
	@echo ' '

test1.bin.hex: test1.bin.mif test1.bin

test1.siz: test1.elf
	@echo 'Invoking: GNU RISC-V Cross Print Size'
	riscv32-anlogic-elf-size --format=berkeley "test1.elf"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(OBJS)$(SECONDARY_FLASH)$(SECONDARY_SIZE)$(ASM_DEPS)$(S_UPPER_DEPS)$(C_DEPS)$(SECONDARY_MIF) test1.elf
	-@echo ' '

secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_MIF) $(SECONDARY_MIF) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
