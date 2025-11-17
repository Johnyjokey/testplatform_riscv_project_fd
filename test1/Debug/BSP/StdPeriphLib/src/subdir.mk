################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/StdPeriphLib/src/anl_printf.c \
../BSP/StdPeriphLib/src/anl_string.c \
../BSP/StdPeriphLib/src/glue.c \
../BSP/StdPeriphLib/src/gpio.c \
../BSP/StdPeriphLib/src/gpio_spi.c \
../BSP/StdPeriphLib/src/interrupt.c \
../BSP/StdPeriphLib/src/sd_spi.c \
../BSP/StdPeriphLib/src/spi_flash.c \
../BSP/StdPeriphLib/src/uart.c 

OBJS += \
./BSP/StdPeriphLib/src/anl_printf.o \
./BSP/StdPeriphLib/src/anl_string.o \
./BSP/StdPeriphLib/src/glue.o \
./BSP/StdPeriphLib/src/gpio.o \
./BSP/StdPeriphLib/src/gpio_spi.o \
./BSP/StdPeriphLib/src/interrupt.o \
./BSP/StdPeriphLib/src/sd_spi.o \
./BSP/StdPeriphLib/src/spi_flash.o \
./BSP/StdPeriphLib/src/uart.o 

C_DEPS += \
./BSP/StdPeriphLib/src/anl_printf.d \
./BSP/StdPeriphLib/src/anl_string.d \
./BSP/StdPeriphLib/src/glue.d \
./BSP/StdPeriphLib/src/gpio.d \
./BSP/StdPeriphLib/src/gpio_spi.d \
./BSP/StdPeriphLib/src/interrupt.d \
./BSP/StdPeriphLib/src/sd_spi.d \
./BSP/StdPeriphLib/src/spi_flash.d \
./BSP/StdPeriphLib/src/uart.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/StdPeriphLib/src/%.o: ../BSP/StdPeriphLib/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: GNU RISC-V Cross C Compiler'
	riscv32-anlogic-elf-gcc -march=rv32imaczicsr_zifencei -mabi=ilp32 -mno-save-restore -O3  -g3 -I"C:\Users\Johnyjoky\Desktop\test_platform\fd_v1.1\test1\BSP\StdPeriphLib" -I"C:\Users\Johnyjoky\Desktop\test_platform\fd_v1.1\test1\BSP\StdPeriphLib\include" -fstrict-volatile-bitfields -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


