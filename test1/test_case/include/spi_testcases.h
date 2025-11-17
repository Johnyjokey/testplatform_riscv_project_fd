/*
 * spi_testcases.h
 *
 *  Created on: 2025年10月30日
 *      Author: Johnyjoky
 */

#ifndef TEST_CASE_INCLUDE_SPI_TESTCASES_H_
#define TEST_CASE_INCLUDE_SPI_TESTCASES_H_

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>


// 可读写地址：0x07-0x0D
#define RW_ADDR_START 0x07
#define RW_ADDR_END   0x0D
#define RW_ADDR_TOTAL  (RW_ADDR_END - RW_ADDR_START + 1)  // 可写地址总数：7

#define MAX_ERROR_COUNT 100  // 最大错误数

uint32_t case01_spi_unified_rw_test(uint32_t test_round);
uint32_t case02_spi_rw1halfword_test(uint32_t test_count);
uint32_t case03_spi_seq_write_test(uint32_t test_count);


// 测例函数类型定义
typedef uint32_t (*TestCaseFunc)(uint32_t);
typedef struct {
    uint16_t case_id;
    TestCaseFunc func;
} TestCaseEntry;

// 错误信息记录
typedef struct {
    uint8_t  write_addr;
    uint16_t write_data;
    uint8_t  read_addr;
    uint16_t read_data;
} ErrorInfo;
extern ErrorInfo g_error_list[MAX_ERROR_COUNT];  // 仅声明，不分配内存
extern uint32_t  g_error_count;



#endif /* TEST_CASE_INCLUDE_SPI_TESTCASES_H_ */
