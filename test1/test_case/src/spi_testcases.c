#include "../include/spi_testcases.h"
#include "gpio.h"


ErrorInfo g_error_list[MAX_ERROR_COUNT] = {0};
uint32_t  g_error_count = 0;  // 测例中记录的错误数量

/**
 * @brief SPI统一读写测试（单次写入多个半字，按单个半字校验/记录错误）
 * @param test_round 测试轮次
 * @return uint32_t 总错误数
 */
uint32_t case01_spi_unified_rw_test(uint32_t test_round)
{
    uint32_t total_fail = 0;               // 总错误计数器
    uint8_t read_buf[128] = {0};  // 读缓冲区（增大至128字节，适配多半字）
    uint16_t write_data[RW_ADDR_TOTAL];    // 写入数据数组（最大存RW_ADDR_TOTAL个半字）
    uint16_t read_data;                   // 解析出的单个半字（读回值）
    uint8_t curr_addr;                    // 当前读写首地址
    uint32_t hw_count;                    // 本轮要写入的半字数量（1~max_possible_hw）
    uint32_t max_possible_hw;             // 本轮最大允许的半字数量（避免地址超界）

    // 重置错误记录（每轮测试前清空）
    g_error_count = 0;
    memset(g_error_list, 0, sizeof(g_error_list));

    for (uint32_t round = 0; round < test_round; round++)
    {
        // 1. 随机生成首地址（0x07~0x0D）
        curr_addr = RW_ADDR_START + (rand() % RW_ADDR_TOTAL);

        // 2. 计算最大允许半字数量（首地址到0x0D的地址总数，不超界）
        max_possible_hw = RW_ADDR_END - curr_addr + 1;

        // 3. 随机生成本轮半字数量（至少1个）
        hw_count = 1 + (rand() % max_possible_hw);

        // 4. 生成hw_count个随机16位数据（待写入）
        for (uint32_t i = 0; i < hw_count; i++)
        {
            write_data[i] = (uint16_t)rand();  // 0x0000~0xFFFF
        }

        // 5. 单次写入多个半字（仅传首地址，无需循环）
        reg_write(curr_addr, hw_count, write_data, read_buf);

        // 6. 解析读回数据，按单个半字校验（关键：逐个比对，逐个记录错误）
        // read_buf格式：[帧头(1B)][地址(1B)][数据1(2B)][数据2(2B)]...[数据n(2B)][CRC(2B)]
        // 有效数据从索引2开始，每个半字占2字节，顺序与write_data一致
        for (uint32_t i = 0; i < hw_count; i++)
        {
            // 提取第i个半字（高字节在前，与写入格式一致）
            read_data = (uint16_t)((read_buf[2 + 2*i] << 8) | read_buf[2 + 2*i + 1]);

            // 校验：写入值 vs 读回值
            if (read_data != write_data[i])
            {
                total_fail++;  // 总错误数递增

                // 记录错误信息（按单个半字存储，地址=首地址+i）
                if (g_error_count < MAX_ERROR_COUNT)
                {
                    g_error_list[g_error_count].write_addr = curr_addr + i;  // 当前半字的写入地址
                    g_error_list[g_error_count].write_data = write_data[i];  // 当前半字的写入值
                    g_error_list[g_error_count].read_addr = curr_addr + i;   // 读取地址（与写入地址一致）
                    g_error_list[g_error_count].read_data = read_data;       // 当前半字的读回值
                    g_error_count++;  // 错误记录数递增
                }
            }
        }
    }

    return total_fail;
}


/**
 * @brief 单半字读写测试
 * @param test_count：测试轮次
 * @note 错误信息记录到全局缓冲区，测例结束后统一发送
 */
uint32_t case02_spi_rw1halfword_test(uint32_t test_count)
{
    uint32_t total_fail = 0;       // 总失败次数
    uint8_t getdata[6] = {0};      // 读回数据缓冲区
    uint8_t addr;                  // 操作地址（读写地址相同）
    uint16_t w_data;               // 写入数据
    uint16_t r_data;               // 读回数据

    // 重置错误记录（每次测例开始前清空）
    g_error_count = 0;
    memset(g_error_list, 0, sizeof(g_error_list));

    for (uint32_t i = 0; i < test_count; i++)
    {
        // 1. 随机选择地址（0x07~0x0D）
        addr = RW_ADDR_START + (rand() % RW_ADDR_TOTAL);

        // 2. 生成随机写入数据
        w_data = (uint16_t)rand();

        // 3. 写入并读回数据
//        reg_write_test(addr, w_data, getdata);
        reg_write(addr, 1, &w_data, getdata);

        // 4. 解析读回数据（按实际协议调整索引）
//        r_data = (uint16_t)((getdata[2] << 8) | getdata[3]);
        r_data = (uint16_t)((getdata[0] << 8) | getdata[1]);

        // 5. 错误检测：记录错误信息（不超过最大容量）
        if (r_data != w_data)
        {
            total_fail++;
            // 若未超过最大记录数，存储错误信息
            if (g_error_count < MAX_ERROR_COUNT)
            {
                g_error_list[g_error_count].write_addr = addr;
                g_error_list[g_error_count].write_data = w_data;
                g_error_list[g_error_count].read_addr = addr;  // 读写地址相同
                g_error_list[g_error_count].read_data = r_data;
                g_error_count++;  // 错误计数递增
            }
        }

        Delay(100);
    }

    return total_fail;
}


/**
 * @brief 按顺序写入特定数据并校验：0x07→0x0107，0x08→0x0208...0x0D→0x070D
 * @param test_count：测试轮次（每轮按顺序写一遍所有地址）
 * @return 总错误次数（读写不一致的次数）
 */
uint32_t case03_spi_seq_write_test(uint32_t test_count)
{
    uint32_t total_fail = 0;       // 总错误计数器
    uint8_t getdata[6] = {0};      // 读回数据缓冲区（reg_write的输出参数）
    uint8_t addr;                  // 当前操作的地址（0x07~0x0D）
    uint16_t w_data;               // 待写入的16位数据
    uint16_t r_data;               // 读回的16位数据

    g_error_count = 0;
    memset(g_error_list, 0, sizeof(g_error_list));

    // 循环执行指定轮次测试（每轮按顺序写所有地址）
    for (uint32_t round = 0; round < test_count; round++)
    {
        // 按顺序遍历0x07~0x0D的每个地址（共7个）
        for (uint8_t i = 0; i < RW_ADDR_TOTAL; i++)
        {
            // 1. 计算当前地址（0x07→0x08→...→0x0D）
            addr = RW_ADDR_START + i;  // i=0→0x07，i=1→0x08...i=6→0x0D

            // 2. 生成对应的数据：高8位为序号（1~7），低8位为地址值
            // 例：i=0→序号1→0x01 << 8 | 0x07 = 0x0107；i=6→序号7→0x07 <<8 |0x0D=0x070D
            w_data = ((uint16_t)(i + 1) << 8) | addr;


            // 3. 写入数据并立即读回（通过reg_write完成写+读）
            reg_write(addr, 1, &w_data, getdata);
//            reg_write_test(addr, w_data, getdata);
            // 4. 解析读回的数据（假设有效数据在getdata[2]和getdata[3]，按实际协议调整）
            r_data = (uint16_t)((getdata[2] << 8) | getdata[3]);

            // 5. 校验：读回值与写入值不一致则错误计数+1
            if (r_data != w_data)
            {
                total_fail++;
                // 若未超过最大记录数，存储错误信息
                if (g_error_count < MAX_ERROR_COUNT)
                {
                    g_error_list[g_error_count].write_addr = addr;
                    g_error_list[g_error_count].write_data = w_data;
                    g_error_list[g_error_count].read_addr = addr;  // 读写地址相同
                    g_error_list[g_error_count].read_data = r_data;
                    g_error_count++;  // 错误计数递增
                }
            }

            // 可选：添加延时，避免SPI通信过于频繁
             Delay(100);
        }
    }

    return total_fail;  // 返回所有轮次的总错误次数
}
