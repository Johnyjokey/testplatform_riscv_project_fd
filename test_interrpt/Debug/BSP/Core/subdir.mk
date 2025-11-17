################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_UPPER_SRCS += \
../BSP/Core/crt.S 

OBJS += \
./BSP/Core/crt.o 

S_UPPER_DEPS += \
./BSP/Core/crt.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/Core/%.o: ../BSP/Core/%.S
	@echo 'Building file: $<'
	@echo 'Invoking: GNU RISC-V Cross Assembler'
	riscv32-anlogic-elf-gcc -march=rv32imaczicsr_zifencei -mabi=ilp32 -mno-save-restore -O0  -g3 -x assembler-with-cpp -D__ASSEMBLY__=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


