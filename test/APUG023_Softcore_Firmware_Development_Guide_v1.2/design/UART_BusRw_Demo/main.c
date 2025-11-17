#include "core.h"
//#define USE_MTIME
#include "uart.h"
#include "gpio.h"
#include "delay.h"
#include "anl_printf.h"
#include "interrupt.h"
#ifdef USE_MTIME
	#include "mtime.h"
#else
	#include "systick.h"
#endif
#include <stdint.h>
static char sys_banner[] = {"- Anlogic eMCU buildtime [" __TIME__" " __DATE__ "] " "rev 1.0\r\n"};
//THIS DEMO IS FOR SYSTICK SYSTEM
#define SYS_FREQ 48000000
#define UART_BAUD 115200
#define GPIO_INTSRC 0x04
#define UART1_INTSRC 0x01
#define TIMEOUT_FREQ 1 // 1 trig per second
unsigned char cmd_buffer[64];
uint8_t cmd_start,cmd_cnt,cmd_ptr;
unsigned char recv_ptr=0;
unsigned char exception_occured;
void parse_command();
void UART1_ISP();
/*
 * Use 0x5A to trigger a read
 * Use 0xA5 to trigger a write
 * Read Sequence: 0x5a 0xXXXXXXXX
 * Write Sequence 0xa5 0xXXXXXXXX 0xYYYYYYYY
 * reply will be return code + direct data, MSB first (in case read)
 * example: 0x00 0xZZZZZZZZ
 * Error code:
 * 0x00 Normal
 * 0x01 Command Timeout
 * 0x02 RESERVED
 * 0x03 Data not aligned
 * 0x04 (Core) Load address misaligned
 * 0x05 (Core) Load access fault
 * 0x06 (Core) Store address misaligned
 * 0x07 (Core) Store access fault
 */
void clear_timer(){
#ifdef USE_MTIME
	uint64_t mtime_calc;
	mtime_calc=0xffffffffffffffff;
	SetMTimeCmp(mtime_calc);
#else
	SetSystickCfg(0x7FFFFFFF,0x0);
	ClrSystickInt();
#endif
}
void enter_uart_crit()
{
//	uint32_t temp1,temp2=UART1_INTSRC;
//	temp1=GetIntMask();
//	temp2=~temp2;
//	SetIntMask(temp1 & temp2);
	TurnOffInterrupt();
}
void exit_uart_crit(){
	//SetIntMask(GetIntMask() | UART1_INTSRC);
	TurnOnInterrupt(0x880);
}

int main()
{
    int i=0,temp;
    Uart_Config UART1_Cfg,UART2_Cfg;
    UART1_Cfg.BaudDivider=(SYS_FREQ/UART_BAUD);
    UART1_Cfg.IntEnable=True;
    UART1_Cfg.Event_ParityCheckFail=False;
    UART1_Cfg.Event_RxFifoHalfFull=False;
    UART1_Cfg.Event_TxFifoHalfEmpty=False;
	UART1_Cfg.Event_RxBufValid=True;
	UART1_Cfg.Event_TxBufEmpty=False;
	UART1_Cfg.RxFifoEnable=False;
	UART1_Cfg.TxFifoEnable=True;
	UART1_Cfg.Parity=NONE;
	UART1_Cfg.Stop=ONE;
	uart_applyConfig(UART,&UART1_Cfg);
#ifdef UART2_PRESENT
	UART2_Cfg.BaudDivider=(SYS_FREQ/UART_BAUD);
    UART2_Cfg.IntEnable=False;
    UART2_Cfg.Event_ParityCheckFail=False;
    UART2_Cfg.Event_RxFifoHalfFull=False;
    UART2_Cfg.Event_TxFifoHalfEmpty=False;
	UART2_Cfg.Event_RxBufValid=True;
	UART2_Cfg.Event_TxBufEmpty=False;
	UART2_Cfg.RxFifoEnable=False;
	UART2_Cfg.TxFifoEnable=True;
	UART2_Cfg.Parity=NONE;
	UART2_Cfg.Stop=ONE;
	uart_applyConfig(UART2,&UART2_Cfg);
    anl_printf("---------------------------------------------------------------- \r\n");
    anl_printf("- SoftCore Demo     : RISCV(Freq.60MHz 32kB RAM. Full Feature) - \r\n");
    anl_printf("- Hardware Platform : EG4S20BG256     SparkRoad EVK            - \r\n");
    anl_printf("- TD Ver.           : TD 5.0.3(24039)                          - \r\n");
    anl_printf("- OS+Build+Debug    : Windows, OpenOCD + Riscv-none-embed.     - \r\n");
    anl_printf("- Test Case         : UART Bus R/W Demo                        - \r\n");
    anl_printf(sys_banner);
    anl_printf("---------------------------------------------------------------- \r\n");
#endif
    SetIntMask(UART1_INTSRC);
    uart_ClrEvent(UART,0xFF);//清除全部UART中断
    ClrIntEvent(0xFFFFFFFF);//Clear all interrupt
    GPIO_A->OUTPUT_ENABLE=0x0000FFFF;
    GPIO_A->OUTPUT=0;
    GPIO_A->GPIO_INTMASK=0;
    cmd_start=0;cmd_ptr=0;
    i=0;
    while (1)
    {
    	i++;
    	//Delay(100);
    	if(i>100000){

    	GPIO_A->OUTPUT=GPIO_A->OUTPUT+1;
#ifdef UART2_PRESENT
    		anl_printf("Pretend we are doing something!\r\n");
#endif
    		i=0;
    	}
    	//UART recv command
    	parse_command();

    }

}

void parse_command(){
	int temp=0,i;
    uint32_t *rd_back;
	enter_uart_crit();
	if(cmd_start==0){
		if(recv_ptr!=cmd_ptr){
			if(cmd_buffer[cmd_ptr]==0x5a | cmd_buffer[cmd_ptr]==0xa5 ){
				cmd_start=cmd_buffer[cmd_ptr];
				//start timer to avoid command timeout
				#ifdef USE_MTIME
					uint64_t mtime_calc;
					mtime_calc=GetMTimeCnt()+(SYS_FREQ/TIMEOUT_FREQ);
					SetMTimeCmp(mtime_calc);
				#else
					SetSystickCfg((SYS_FREQ/TIMEOUT_FREQ),0x1);
					ClrSystickInt();
				#endif
				//cmd_ptr=(cmd_ptr+1)&0x3f;
				//break;
			}
			else{
				//uart_write(UART2,cmd_buffer[cmd_ptr]);
			}
			cmd_ptr=(cmd_ptr+1)&0x3f;
		}
	}
	else if(exception_occured){
		uart_write(UART,exception_occured);
		cmd_start=0;
		exception_occured=0;
		clear_timer();
	}
	else if(cmd_start==0x5a){ //read command
		if(recv_ptr >= ((cmd_ptr+4)&0x3f))
		{
			clear_timer();
			for(i=0;i<4;i++){
				temp=(temp<<8)+cmd_buffer[cmd_ptr];
				cmd_ptr=(cmd_ptr+1)&0x3f;
			}
			if(temp&0x02) //not aligned access
			{
				uart_write(UART,0x03);
			}
			else
			{
				rd_back=(uint32_t *)temp;
				temp=*rd_back;
				if(exception_occured==0)
				{
					unsigned char *rd_ptr;
					rd_ptr=(uint8_t *)&temp;
					uart_write(UART,0x00);
					for(i=0;i<4;i++)
						uart_write(UART,*(rd_ptr+3-i));
				}
				else
				{
					uart_write(UART,exception_occured);
				}

			}
			cmd_start=0;
			exception_occured=0;
		}
	}
	else if(cmd_start==0xa5){
		if(recv_ptr >= ((cmd_ptr+8)&0x3f))
			{
				for(i=0;i<4;i++){
					temp=(temp<<8)+cmd_buffer[cmd_ptr];
					cmd_ptr=(cmd_ptr+1)&0x3f;
				}
				if(temp&0x02) //not aligned access
				{
					uart_write(UART,0x03);
				}
				else
				{
					rd_back=(uint32_t *)temp;
					for(i=0;i<4;i++){
						temp=(temp<<8)+cmd_buffer[cmd_ptr];
						cmd_ptr=(cmd_ptr+1)&0x3f;
					}
					*rd_back=temp;
					if(exception_occured==0)
					{
						uart_write(UART,0x00);
					}
					else
					{
						uart_write(UART,exception_occured);
					}

				}
				cmd_start=0;
				exception_occured=0;
				clear_timer();
			}
	}
	exit_uart_crit();
}

void SoftISP()
{

}

void ExternalISP()
{
    uint32_t temp;
    temp=GetIntEvent();
    if(temp&UART1_INTSRC)
        UART1_ISP();
    else
    {
        anl_printf("UNKNOWN INT SRC! SRC= 0x%x",temp);
        ClrIntEvent(0xFFFFFFFF);
    }
}

void UART1_ISP()
{
	//char recv_value;

	while(uart_GetEvent(UART,UartRxVld))
	{
		cmd_buffer[recv_ptr]=uart_read(UART);
		recv_ptr=(recv_ptr+1)&0x3f;
	}
	uart_ClrEvent(UART,0xFF);
    ClrIntEvent(UART1_INTSRC);
}


void TimerISP()
{
	clear_timer();
	exception_occured=0x1;
    return;
}
