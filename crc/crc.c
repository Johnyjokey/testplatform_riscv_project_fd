#include <stdio.h>

#include <stdint.h>

#define SEED 0xFFFF
#define POLY 0x8005


uint16_t crc16(uint8_t *d, int n) {
    int i, j;
    uint16_t c;
    c = SEED;  // 初始化CRC寄存器（种子值）
    for (i = 0; i < n; i++) {          // 遍历每个字节
        c ^= (uint16_t)d[i] << 8;      // 将当前字节移到CRC的高8位
        for (j = 0; j < 8; j++) {      // 处理字节的每个位（共8位）
            if (c & 0x8000) {          // 检查最高位（MSB）是否为1
                c = (c << 1) ^ POLY;    // 左移1位后与多项式异或
            } else {
                c = c << 1;             // 仅左移1位
            }
        }
    }
    return c;  // 返回最终的CRC值
}
//21_00_5f_e8_99_f8_90_89_e1_32
 int main(int argc, char *argv[])                                                                   
{
    uint8_t data[]={0x21,0x00,0x5f,0xe8,0x99,0xf8,0x90,0x89,0xe1,0x32};
    uint16_t crc=crc16(data,10);
    printf("crc=0x%04x",crc);

    return 0;
}
