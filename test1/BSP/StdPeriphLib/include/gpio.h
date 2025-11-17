
/*
 * Anlogic Softcore GPIO
 * For Anlogic Softcore BSP
 * Engineer: Xiaoyu HONG
 */

#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>
#include <string.h>
#include "core.h"

extern int state;
#define SEED 0xFFFF
#define POLY 0x8005

typedef struct
{
  volatile uint32_t INPUT;
  volatile uint32_t OUTPUT;
  volatile uint32_t OUTPUT_ENABLE;
  volatile uint32_t GPIO_INTMASK;
} Gpio_Reg;

#define FRAME_HEADER_0  0x5A
#define FRAME_HEADER_1  0xA5
#define CMD_RUN_CASE    0x1001  // 运行指定测例的命令字
#define CMD_ACK         0x8001  // 成功应答
#define CMD_NACK        0x8002  // 失败应答
#define CMD_CASELIST    0x8003  // mcu返回测例
#define CMD_LOG         0x9001  // mcu上报的日志
#define CMD_CASE_RESULT 0x9002  // mcu上报单个用例的测试结果

void Delay(int cycle);
int spi_s_r(uint8_t*data);//slave mode revise
void spi_s_s(uint8_t*data); //slave mode send
void spi_m_s(uint8_t *data,int n);//master mode send
void spi_m_r(uint8_t*data,int n);//master mode revise 下降沿取倄1�7

int cmd(uint8_t*senddata,uint8_t*getdata,uint8_t*errdata,int n);
void runcase(uint8_t msg_id1, uint8_t msg_id2, uint16_t case_id, uint32_t test_param, uint8_t* tx_data);

int reg_read(uint8_t addr, uint8_t n_words, uint8_t* getdata);
int reg_write(uint8_t addr, uint8_t n_words, uint16_t* data, uint8_t* getdata);

int reg_read_test(uint8_t addr,uint8_t*getdata);
int reg_write_test(uint8_t addr,uint16_t data,uint8_t*getdata);
uint16_t crc16(uint8_t *d, int n);


void GetCmd();


#endif /* GPIO_H_ */


