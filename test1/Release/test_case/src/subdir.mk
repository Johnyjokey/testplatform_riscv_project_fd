################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../test_case/src/spi_testcases.c 

OBJS += \
./test_case/src/spi_testcases.o 

C_DEPS += \
./test_case/src/spi_testcases.d 


# Each subdirectory must supply rules for building sources it contributes
test_case/src/%.o: ../test_case/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: GNU RISC-V Cross C Compiler'
	riscv32-anlogic-elf-gcc -march=rv32imaczicsr_zifencei -mabi=ilp32 -mno-save-restore -O3  -g -I"E:\work_space\test1\BSP\StdPeriphLib" -I"E:\work_space\test1\BSP\StdPeriphLib\include" -fstrict-volatile-bitfields -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


