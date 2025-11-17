#include "gpio.h"

#include "../../../test_case/include/spi_testcases.h"

TestCaseEntry test_cases[] = {
    {0x0001, case01_spi_unified_rw_test},
	{0x0002, case02_spi_rw1halfword_test},
	{0x0003, case03_spi_seq_write_test},
};
#define CASE_COUNT (sizeof(test_cases) / sizeof(TestCaseEntry))


void Delay(int cycle)
{
    int i;
    for (i=0;i<cycle;i++)
        asm volatile(
            "add x0, x0, x0"
        );
}


int spi_s_r(uint8_t*data)//slave mode revise
{

	int i=0,j=0;

//	if((GPIO_A->INPUT&0b0000000000010000)==0)//pa4:cs片��1�7
//	{
	//GPIO_A->OUTPUT_ENABLE=0x06;

	 while((GPIO_A->INPUT&0b0000000000010000)==0)//pa4:cs片��1�7
	{

		for(i=0;i<8;i++)
		{
//		    GPIO_A->OUTPUT_ENABLE=i;
			while((GPIO_A->INPUT&0b0000000000100000)==0);//sclk
			if((GPIO_A->INPUT&0b0000000001000000)>=1)//mosi
			{
				data[j]=(data[j]<<1)+1;

			 }
			else
			{
				data[j]=(data[j]<<1);

			}

			while((GPIO_A->INPUT&0b0000000000100000)>=1);//sclk


		}

		GPIO_A->OUTPUT_ENABLE=data[j];
		j++;
		//GPIO_A->OUTPUT_ENABLE=data[j];
		GPIO_A->OUTPUT_ENABLE=0x04;


		//while((GPIO_A->INPUT&0b0000000000010000)==0);


	}

	 state++;
	 GPIO_A->OUTPUT_ENABLE=0x09;
	 return j;//接收的数据位

}


void spi_s_s(uint8_t*data) //slave mode send
{

	int i=1,j=0;
	while((GPIO_A->INPUT&0b0000000000100000)==1)
		GPIO_A->OUTPUT_ENABLE=0xff;

	GPIO_A->OUTPUT_ENABLE=i;
	GPIO_A->OUTPUT=data[j]>>7;
    while((GPIO_A->INPUT&0b0000000000100000)==0);//sclk
    while((GPIO_A->INPUT&0b0000000000100000)>=1);//sclk


		while((GPIO_A->INPUT&0b0000000000010000)==0)//csn=0
		{


			for(i=1;i<8;i++)
			{
				GPIO_A->OUTPUT=(data[j]>>7-i);//|0b1111100000;
				GPIO_A->OUTPUT_ENABLE=i;
				while((GPIO_A->INPUT&0b0000000000100000)==0);//sclk
				while((GPIO_A->INPUT&0b0000000000100000)>=1);//sclk


				//GPIO_A->OUTPUT=(data[j]>>7-i);//|0b1111100000;
				//GPIO_A->OUTPUT_ENABLE=i;

				//while((GPIO_A->INPUT&0b0000000000100000)==1);//sclk
//				while((GPIO_A->INPUT&0b0000000000100000)==0);//sclk
//               while(((GPIO_A->INPUT&0b0000000000100000)==1));//sclk


				//GPIO_A->OUTPUT_ENABLE=0xf;




			}
			j++;


			//GPIO_A->OUTPUT_ENABLE=0x0;
			GPIO_A->OUTPUT=data[j]>>7;//|0b1111100000;
			//while((GPIO_A->INPUT&0b0000000000100000)==0)//sclk

			while(((GPIO_A->INPUT&0b0000000000100000)|(GPIO_A->INPUT&0b0000000000010000))==0);//sclk
			while((GPIO_A->INPUT&0b0000000000100000)>=1);//sclk





			//GPIO_A->OUTPUT_ENABLE=0xf;

//		}
		//GPIO_A->OUTPUT_ENABLE=0xa;
		GPIO_A->OUTPUT=0b00010000000;//m_sc拉高




		state++;

	}

}




void spi_m_s(uint8_t*data,int n)//master mode send
{
	int i=0,j=0;
	GPIO_A->OUTPUT=0b00010000000;//m_sc拉高

	GPIO_A->OUTPUT=0b00000000000;//m_cs拉低

	for(j=0;j<n;j++)
	{
		for(i=0;i<8;i++)
		{
			//Delay(1);

			if((data[j]&(0b10000000>>i))>=1)
			{
				GPIO_A->OUTPUT=0b01100000000;
			}
			else
			{
				GPIO_A->OUTPUT=0b00100000000;
			}
			//Delay(1);


			if((data[j]&(0b10000000>>i))>=1)
			{
				GPIO_A->OUTPUT=0b01000000000;
			}
			else
			{
				GPIO_A->OUTPUT=0b00000000000;
			}

		}
	}


	GPIO_A->OUTPUT=0b00010000000;//m_sc拉高


}



void spi_m_r(uint8_t* data, int n)
{
    int i, j;

    GPIO_A->OUTPUT = 0b00000000000; // m_cs拉低
    // 调整CS前肩时间
    Delay(15);

    for(j = 0; j < n; j++)
    {
        data[j] = 0; // 初始化数据

        // 统一处理8个bit
        for(i = 0; i < 8; i++)
        {
            // SCK高电平阶段
            GPIO_A->OUTPUT = 0b00100000000; // sclk高
            Delay(15); // 增加SCK高电平时间

            // SCK低电平阶段（下降沿采样）
            GPIO_A->OUTPUT = 0b00000000000; // sclk低
            Delay(10); // SCK低电平时间

            // 采样数据位
            if((GPIO_A->INPUT & 0b10000000000) != 0)
            {
                // 将新bit放到最低位，然后左移
                data[j] = (data[j] << 1) | 0x01;
            }
            else
            {
                data[j] = data[j] << 1;
            }
        }

        GPIO_A->OUTPUT_ENABLE = data[j]; // 调试输出
    }

    GPIO_A->OUTPUT = 0b00010000000; // m_sc拉高
}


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

int cmd(uint8_t*senddata,uint8_t*getdata,uint8_t*errdata,int n)
{
	int errflag=0;
	uint16_t sendcrc,getcrc;
	getcrc = crc16(getdata,n-2);

	GPIO_A->OUTPUT_ENABLE=0x00000011;
	// 1. 校验crc
	if((((getcrc>>8) & 0xff) != getdata[n-2]) | ((getcrc & 0xff) != getdata[n-1]))
	{
		errflag=2;
	}
    // 2. 校验帧头
    if (getdata[0] != 0x5a || getdata[1] != 0xa5) {
        errflag = 3;
    }

//    uint16_t cmd_word = ((uint16_t)getdata[4] << 8) | getdata[5];
    if (errflag == 0) {
	    if(getdata[4]==0x00 && getdata[5]==0x02)  //cmd=0002 返回用例列表
			{
				//GPIO_A->OUTPUT_ENABLE=0xaa;
				//senddata[] = 0x00;
				senddata[0] = FRAME_HEADER_0;
				senddata[1] = FRAME_HEADER_1;
				senddata[2] = getdata[2];  // 动态值，消息id
				senddata[3] = getdata[3];  // 动态值
				//命令字，返回case list  8003
				senddata[4] = (CMD_CASELIST >> 8) & 0xFF;
				senddata[5] = CMD_CASELIST & 0xFF;
				//数据长度
//				senddata[6] = 0x00;
//				senddata[7] = 0x00;
//				senddata[8] = 0x00;
//				senddata[9] = 0x12;
//				senddata[10] = 't';
//				senddata[11] = 'e';
//				senddata[12] = 's';
//				senddata[13] = 't';
//				senddata[14] = '1';
//				senddata[15] = ';';
//				senddata[16] = 't';
//				senddata[17] = 'e';
//				senddata[18] = 's';
//				senddata[19] = 't';
//				senddata[20] = '2';
//				senddata[21] = ';';
//				senddata[22] = 't';
//				senddata[23] = 'e';
//				senddata[24] = 's';
//				senddata[25] = 't';
//				senddata[26] = '3';
//				senddata[27] = ';';
//				sendcrc=crc16(senddata,28);
//				senddata[28] =(sendcrc>>8)&0xff;
//				senddata[29] =sendcrc&0xff;
				const char* caselist_str = "01_unified;02_halfword;03_seq;";
				uint32_t str_len = strlen(caselist_str);

				//数据长度
				senddata[6] = (str_len >> 24) & 0xFF;  // 长度最高8位
				senddata[7] = (str_len >> 16) & 0xFF;  // 长度次高8位
				senddata[8] = (str_len >> 8) & 0xFF;   // 长度次低8位
				senddata[9] = str_len & 0xFF;          // 长度最低8位

				// 安全复制：确保不超过senddata剩余容量（64-12=52字节）
				uint32_t max_copy_len = 64 - 12;
				if (str_len > max_copy_len) {
				    str_len = max_copy_len; // 截断（尽量避免截断中文，建议提前缩短字符串）
				}
				// 复制字符串到senddata（从索引10开始）
				memcpy(&senddata[10], caselist_str, str_len);  // 复制str_len字节


				// 3. 动态计算CRC校验长度并计算CRC
				uint32_t crc_len = 10 + str_len;  // 固定前缀（10）+ 字符串（str_len）= 参与CRC的总长度
				uint16_t sendcrc = crc16(senddata, crc_len);


				// 4. 动态存储CRC值（位置 = crc_len 和 crc_len+1）
				senddata[crc_len] = (sendcrc >> 8) & 0xff;    // CRC高8位
				senddata[crc_len + 1] = sendcrc & 0xff;       // CRC低8位



			}
			else if(getdata[4]==0x00 && getdata[5]==0x01)  //cmd=0001 测试连通
			{
				senddata[0] = 0x5a; senddata[1] = 0xa5;
				senddata[2] = getdata[2];  senddata[3] = getdata[3];
				senddata[4] = 0x80; senddata[5] = 0x01;
				senddata[6] = 0x00; senddata[7] = 0x00; senddata[8] = 0x00; senddata[9] = 0x00;


				sendcrc=crc16(senddata,10);
				senddata[10] = (sendcrc>>8)&0xff;
				senddata[11] = sendcrc&0xff;




			}
			else if(getdata[4]==0x10 && getdata[5]==0x01)  // cmd=1001 运行指定id测例
			{
			    uint8_t msg_id1 = getdata[2];
			    uint8_t msg_id2 = getdata[3];
			    uint32_t payload_len = ((uint32_t)getdata[6] << 24) |
			                           ((uint32_t)getdata[7] << 16) |
			                           ((uint32_t)getdata[8] << 8) |
			                           getdata[9];

			    uint32_t valid_data_len = n - 2;  // 排除2字节CRC
			    if (payload_len < 3) {
			        errflag = 1;
			    } else if (payload_len > valid_data_len - 10) {
			        errflag = 1;
			    } else {
			        uint32_t param_len = payload_len - 2;  // N = 负载长度 - 2字节case_id
			        uint32_t param_end_idx = 12 + param_len - 1;
			        if (param_end_idx >= valid_data_len) {
			            errflag = 1;
			        } else {
			            // 提取case_id
			            uint16_t case_id = ((uint16_t)getdata[10] << 8) | getdata[11];

			            // 解析test_param（关键修改）
			            const uint8_t* param_ptr = &getdata[12];  // 指向原始参数字节
			            uint32_t test_param = 0;
			            for (uint32_t i = 0; i < param_len; i++) {
			                test_param = (test_param << 8) | param_ptr[i];  // 用指针访问字节
			            }

			            // 调用runcase
			            runcase(msg_id1, msg_id2, case_id, test_param, senddata);
			        }
			    }
			}

			else {
				GPIO_A->OUTPUT_ENABLE=0x00000055;
				//命令不存在
				errflag=4;

			}
    }

	return errflag;

}



void runcase(uint8_t msg_id1, uint8_t msg_id2, uint16_t case_id, uint32_t test_param, uint8_t* tx_data) {
    // 1. 查找对应的测例函数
    TestCaseFunc target_func = NULL;
    for (uint32_t i = 0; i < CASE_COUNT; i++) {
        if (test_cases[i].case_id == case_id) {
            target_func = test_cases[i].func;
            break;
        }
    }

    // 2. 填充帧头和消息ID（固定部分）
    tx_data[0] = FRAME_HEADER_0;  // 0x5a
    tx_data[1] = FRAME_HEADER_1;  // 0xa5
    tx_data[2] = msg_id1;         // 消息ID高8位（回显主机ID）
    tx_data[3] = msg_id2;         // 消息ID低8位


    if (target_func) {
        // 3. 执行测例并获取总失败次数（测例会填充g_error_list和g_error_count）
        uint32_t fail_count = target_func(test_param);

        // 4. 计算负载总长度：基础4字节 + 错误数×6字节（每个错误6字节）
        uint32_t base_len = 4;                          // 基础负载长度（case_id(2) + fail_count(2)）
        uint32_t error_len = g_error_count * 6;          // 错误集总长度（每个错误：1+2+1+2=6字节）
        uint32_t total_payload_len = base_len + error_len;  // 总负载长度


        // 5. 填充命令字（固定为CMD_CASE_RESULT 9002）
        tx_data[4] = (CMD_CASE_RESULT >> 8) & 0xFF;
        tx_data[5] = CMD_CASE_RESULT & 0xFF;

        // 6. 填充总负载长度（大端模式，6~9字节）
        tx_data[6] = (total_payload_len >> 24) & 0xFF;
        tx_data[7] = (total_payload_len >> 16) & 0xFF;
        tx_data[8] = (total_payload_len >> 8) & 0xFF;
        tx_data[9] = total_payload_len & 0xFF;

        // 7. 填充基础负载（10~12字节：case_id + 总失败次数）
        tx_data[10] = (case_id >> 8) & 0xFF;  // case_id高8位（保留在前2字节）
        tx_data[11] = case_id & 0xFF;         // case_id低8位
        tx_data[12] = (fail_count >> 8) & 0xFF;      // 总失败次数（低8位，如需完整32位可扩展为4字节）
        tx_data[13] = fail_count & 0xFF;

        // 8. 从tx_data[14]开始填充错误集（每个错误6字节）
        uint32_t data_idx = 14;  // 错误集起始索引
        for (uint32_t i = 0; i < g_error_count; i++) {
            // 单个错误信息：write_addr(1) + write_data(2) + read_addr(1) + read_data(2)
            tx_data[data_idx++] = g_error_list[i].write_addr;
            tx_data[data_idx++] = (g_error_list[i].write_data >> 8) & 0xFF;  // 写数据高8位
            tx_data[data_idx++] = g_error_list[i].write_data & 0xFF;         // 写数据低8位
            tx_data[data_idx++] = g_error_list[i].read_addr;
            tx_data[data_idx++] = (g_error_list[i].read_data >> 8) & 0xFF;   // 读数据高8位
            tx_data[data_idx++] = g_error_list[i].read_data & 0xFF;          // 读数据低8位
        }

        // 9. 计算CRC：覆盖帧头到负载末尾（前10字节 + 总负载长度）
        uint32_t crc_len = 10 + total_payload_len;  // 0~9字节（帧头+ID+命令+长度） + 负载
        uint16_t crc = crc16(tx_data, crc_len);
        tx_data[crc_len] = (crc >> 8) & 0xFF;       // CRC高8位
        tx_data[crc_len + 1] = crc & 0xFF;          // CRC低8位


    } else {
        // 测例ID不存在：保持原有失败应答逻辑
        tx_data[4] = (CMD_NACK >> 8) & 0xFF;
        tx_data[5] = CMD_NACK & 0xFF;
        tx_data[6] = 0x00;
        tx_data[7] = 0x00;
        tx_data[8] = 0x00;
        tx_data[9] = 0x02;  // 负载长度2字节
        tx_data[10] = 0x14;
        tx_data[11] = 0x05;  //错误码1405
        // 计算CRC（覆盖前12字节）
        uint16_t crc = crc16(tx_data, 12);
        tx_data[12] = (crc >> 8) & 0xFF;
        tx_data[13] = crc & 0xFF;
    }
}



int reg_read(uint8_t addr, uint8_t n_words, uint8_t* getdata) {
    int errflag = 0;
    static uint8_t tx_buf[68] = {0};  // 发送缓冲区（足够容纳最大帧）
    uint16_t tx_len = 0;

    // 1. 参数合法性检查
    if (n_words < 1 || n_words > 32 || getdata == NULL) {
    	GPIO_A->OUTPUT_ENABLE=0x000000ee;
        return -1;
    }

    // 2. 构建读请求帧：帧头(1) + 地址(1) + 空数据字节(1) CRC(2)
    tx_buf[tx_len++] = 0x00 | ((n_words - 1) & 0x1F);  // 帧头：读指令 + 半字数-1
    tx_buf[tx_len++] = addr;                                   // 寄存器首地址
    tx_buf[tx_len++] = 0x00;
    // 3. 计算CRC（覆盖帧头+地址）
    uint16_t sendcrc = crc16(tx_buf, tx_len);
    tx_buf[tx_len++] = (sendcrc >> 8) & 0xFF;  // CRC高字节
    tx_buf[tx_len++] = sendcrc & 0xFF;         // CRC低字节

    // 4. 发送读请求 + 等待从设备准备数据
    spi_m_s(tx_buf, tx_len);
    Delay(100);

    // 5. 接收响应数据（帧头+地址+数据+CRC）
    uint16_t rx_len = 1 + 1 + (n_words * 2) + 2;
    spi_m_r(getdata, rx_len);

    return errflag;
}

int reg_write(uint8_t addr, uint8_t n_words, uint16_t* data, uint8_t* getdata) {
    int errflag = 0;

    static uint8_t tx_buf[68] = {0};  // static 存储在全局数据区，初始化一次
    uint16_t tx_len = 0;
    // 1. 参数合法性检查
    if (n_words < 1 || n_words > 32 || data == NULL || getdata == NULL) {
    	GPIO_A->OUTPUT_ENABLE=0x000000ee;
        return -1;
    }

    // 2. 构建写请求帧：帧头(1) + 地址(1) + 数据(2*n_words) + CRC(2)
    tx_buf[tx_len++] = 0x40 | ((n_words - 1) & 0x1F);  // 帧头：写指令 + 半字数-1
    tx_buf[tx_len++] = addr;                                    // 寄存器首地址
    // 追加多个半字数据（高字节在前，符合SPI传输习惯）

    for (uint16_t i = 0; i < n_words; i++) {

//        GPIO_A->OUTPUT_ENABLE = 0x000000AA;
//        // 访问 data[i] 前：确认指针是否合法
//        uint16_t temp_data = data[i];  // 先缓存，避免直接写入 tx_buf 时溢出
//        GPIO_A->OUTPUT_ENABLE = 0x000000BB;
//        Delay(5);
//        // 写入 tx_buf：确认是否是 tx_buf 写溢出
//        tx_buf[tx_len++] = (temp_data >> 8) & 0xFF;
//        GPIO_A->OUTPUT_ENABLE = 0x000000CC;
//        Delay(5);
//        tx_buf[tx_len++] = temp_data & 0xFF;
//        GPIO_A->OUTPUT_ENABLE = 0x000000DD;
//        Delay(5);
		GPIO_A->OUTPUT_ENABLE=0x000000aa;
		tx_buf[tx_len++] = (data[i] >> 8) & 0xFF;  // 半字高字节
		GPIO_A->OUTPUT_ENABLE=0x000000bb;
		tx_buf[tx_len++] = data[i] & 0xFF;         // 半字低字节
    }

    // 循环后：确认循环是否正常退出
    GPIO_A->OUTPUT_ENABLE = 0x000000EE;

    // 3. 计算CRC（覆盖帧头+地址+所有数据）
    uint16_t sendcrc = crc16(tx_buf, tx_len);
    tx_buf[tx_len++] = (sendcrc >> 8) & 0xFF;  // CRC高字节
    tx_buf[tx_len++] = sendcrc & 0xFF;         // CRC低字节

    GPIO_A->OUTPUT_ENABLE=0x000000bb;
    // 4. 发送写请求 + 等待写入完成
    GPIO_A->OUTPUT = 0b00010000000;  // m_sc拉高
    spi_m_s(tx_buf, tx_len);
    Delay(100);

    // 5. 发送读请求，读取从设备响应（确认写入结果）
    reg_read(addr, n_words, getdata);

    return errflag;
}


int reg_read_test(uint8_t addr,uint8_t*getdata)
{
	int errflag=0;
	uint8_t readdata[20]={0x00,addr,0x00,0x00,0x00};

	uint16_t sendcrc=0;
	sendcrc=crc16(readdata,3);
	readdata[3]=(sendcrc>>8)&0xff;
	readdata[4]=sendcrc&0xff;
	spi_m_s(readdata,5);
	spi_m_r(getdata,6);
	//GPIO_A->OUTPUT_ENABLE=sendcrc;

	return errflag;
}

int reg_write_test(uint8_t addr,uint16_t data,uint8_t*getdata)
{
	int errflag=0;
	uint8_t writedata[20]={0x40,addr, 0x00,0x00, 0x00,0x00};
	uint8_t readdata[20]={0x00,addr, 0x00, 0x00,0x00};
	writedata[2]=(data>>8)&0xff;
	writedata[3]=data&0xff;

	uint16_t sendcrc=0;
	sendcrc=crc16(writedata,4);
	writedata[4]=(sendcrc>>8)&0xff;
	writedata[5]=sendcrc&0xff;
	//GPIO_A->OUTPUT_ENABLE=writedata[3];
	GPIO_A->OUTPUT=0b00010000000;//m_sc拉高
	spi_m_s(writedata,6);
	Delay(100);



	sendcrc=crc16(readdata,3);
	readdata[3]=(sendcrc>>8)&0xff;
	readdata[4]=sendcrc&0xff;
	spi_m_s(readdata,5);
    Delay(200);
	spi_m_r(getdata,6);
	return errflag;

}






int state=0;
void GetCmd()
{
	static uint8_t senddata[64]={0x00,0x5a,0xa5};
	static uint8_t getdata[32]={0};
	static int errflag=0;
	static int n=0;
	uint16_t test;
	static uint8_t errdata[64] = {0x5a,0xa5, 0x00,0x00, 0x80,0x02, 0x00,0x00,0x00,0x02, 0x11,0x01, 0x00,0x00};  //通用错误码1101

	GPIO_A->OUTPUT_ENABLE=0x000000dd;
	n = spi_s_r(getdata);
	errflag = cmd(senddata,getdata,errdata,n);
	if(errflag==0)
	{
		GPIO_A->OUTPUT_ENABLE=0x000000ff;
	    spi_s_s(senddata);
	}
	else
    {
		GPIO_A->OUTPUT_ENABLE=0x00000aa;
		//动态消息ID
		errdata[2] = getdata[2];
		errdata[3] = getdata[3];

		// 根据errflag给errdata[10-11]赋对应错误码
		switch (errflag)
		{
			case 1:  // 通用错误，错误码0x01
				errdata[10] = 0x11;  // 错误码高8位
				errdata[11] = 0x01;  // 错误码低8位
				break;
			case 2:  // CRC错误，错误码0x02
				errdata[10] = 0x11;
				errdata[11] = 0x02;
				break;
			case 3:  // 帧头错误，错误码0x03
				errdata[10] = 0x11;
				errdata[11] = 0x03;
				break;
			case 4:  // 命令错误，错误码0x04
				errdata[10] = 0x11;
				errdata[11] = 0x04;
				break;
			case 5:  // 测例编号错误，错误码0x05
				errdata[10] = 0x11;
				errdata[11] = 0x05;
				break;
			default:  // 未知错误
				errdata[10] = 0x11;
				errdata[11] = 0xFF;
				break;
		}

		// 计算CRC（包含错误码的前12字节）
		uint16_t sendcrc = crc16(errdata, 12);
		errdata[12] = (sendcrc >> 8) & 0xFF;  // CRC高8位
		errdata[13] = sendcrc & 0xFF;         // CRC低8位


	    spi_s_s(errdata);

    }
	//spi_s_s(getdata);
	GPIO_A->OUTPUT_ENABLE=0x000000ee;




//	if(state==0)
//	    	{
//		GPIO_A->OUTPUT_ENABLE=0x00000001;
//	    		n=spi_s_r(getdata);
//
//
//	    	}
//	    	else if(state==1)
//	    	{
//	    		errflag=cmd(senddata,getdata,errdata,n);
//	    		GPIO_A->OUTPUT_ENABLE=0x00000002;
//
//
//
//	    		state=2;
//
//
//
//	    		//GPIO_A->OUTPUT_ENABLE=state;
//
//	    	}
//	    	else if(state==2)
//	    	{
//	    		if(errflag==0)
//	    		{
//	    			spi_s_s(senddata);
//	    		}
//	    		else
//	    		{
//	    			spi_s_s(errdata);
//
//	    		}
//
//
//	    		//GPIO_A->OUTPUT_ENABLE=state;
//
//
//
//	    	}
//	    	else if(state==3)
//	    	{
//	    		state=0;
//	    		//GPIO_A->OUTPUT_ENABLE=state;
//
//
//	    	}
//	    	else if(state==4)
//	    	{
//
//
//	    		//spi_s_s(data2);
//
//	    	}
//	    	else if(state==5)
//	    	{
//
//
//	    	}
//	    	else if(state==6)
//	    	{
//
//
//	    	}
//	    	else if(state==7)
//	    	    	{
//
//
//	    	    	}
//	    	else if(state==8)
//	    	    	{
//
//	    	    		state=0;
//	    	    	}
}







