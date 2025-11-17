/*
 * Anlogic Softcore Peripheral Address Define File
 * For Anlogic Softcore BSP
 * Engineer: Xiaoyu HONG
 */
//#define AXI_VERSION
#ifndef __CORE_H__
#define __CORE_H__

#ifdef AXI_VERSION
#define CLSIC_BASE 0xF0280000

#define UART      ((Uart_Reg*)(0xF0200000))
#define GPIO_A    ((Gpio_Reg*)(0xF0200100))
#define SPI       ((Spi_Reg*) (0xF0200200))
#define I2C       ((I2c_Reg*) (0xF0200300))
#define UART2     ((Uart_Reg*)(0xF0200400))

#else

#define CLSIC_BASE 0x10000000


#include <string.h>

#define UART      ((Uart_Reg*)(0xF0000000))
#define GPIO_A    ((Gpio_Reg*)(0xF0000100))
#define SPI       ((Spi_Reg*) (0xF0000200))
#define I2C       ((I2c_Reg*) (0xF0000300))
#endif

#endif /* __CORE_H__ */
