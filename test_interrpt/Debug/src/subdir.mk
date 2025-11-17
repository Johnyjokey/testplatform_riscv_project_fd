################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/main.c 

OBJS += \
./src/main.o 

C_DEPS += \
./src/main.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: GNU RISC-V Cross C Compiler'
	riscv32-anlogic-elf-gcc -march=rv32imaczicsr_zifencei -mabi=ilp32 -mno-save-restore -O0  -g3 -I"C:\Users\Johnyjoky\Desktop\test_platform\fd_v1.1\test_interrpt\BSP\StdPeriphLib" -I"C:\Users\Johnyjoky\Desktop\test_platform\fd_v1.1\test_interrpt\BSP\StdPeriphLib\include" -fstrict-volatile-bitfields -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


