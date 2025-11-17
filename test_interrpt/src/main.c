#include "core.h"
#define USE_MTIME
#include "uart.h"
#include "gpio.h"
#include "anl_printf.h"
#include "interrupt.h"
#include <stdlib.h>
#ifdef USE_MTIME
	#include "mtime.h"

#else
	#include "systick.h"
#endif


static char sys_banner[] = {"- Anlogic eMCU buildtime [" __TIME__" " __DATE__ "] " "rev 1.0\r\n"};
//THIS DEMO IS FOR SYSTICK SYSTEM
#define SYS_FREQ 133333333
#define UART_BAUD 115200
#define GPIO_INTSRC 0x04
#define UART1_INTSRC 0x01
#define TIM_TRIG_FREQ 1 // 1 trig per second

void Delay(int cycle)
{
    int i;
    for (i=0;i<cycle;i++)
        asm volatile(
            "add x0, x0, x0"
        );
}
int i=0;
int main()
{
	//char aaa[]="hello";


    uint64_t mtime_calc;
    Uart_Config UART1_Cfg;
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
    anl_printf("---------------------------------------------------------------- \r\n");
    anl_printf("- SoftCore Demo     : RISCV(Freq.60MHz 32kB RAM. Full Feature) - \r\n");
    anl_printf("- Hardware Platform : EG4S20BG256     SparkRoad EVK            - \r\n");
    anl_printf("- TD Ver.           : TD 5.0.3(24039)                          - \r\n");
    anl_printf("- OS+Build+Debug    : Windows, OpenOCD + Riscv-none-embed.     - \r\n");
    anl_printf("- Test Case         : UART Interrupt Demo                      - \r\n");
    anl_printf(sys_banner);
    anl_printf("---------------------------------------------------------------- \r\n");
#ifdef USE_MTIME
	mtime_calc=GetMTimeCnt()+(SYS_FREQ/TIM_TRIG_FREQ);
    SetMTimeCmp(mtime_calc);
#else
    SetSystickCfg((SYS_FREQ/TIM_TRIG_FREQ),True);
    ClrSystickInt();
#endif

    SetIntMask(UART1_INTSRC | GPIO_INTSRC);
    uart_ClrEvent(UART,0xFF);//清除全部UART中断
    ClrIntEvent(0xFFFFFFFF);//Clear all interrupt
    GPIO_A->OUTPUT_ENABLE=0x0000F0FF;
    GPIO_A->GPIO_INTMASK=0xF00F; //allow all GPIO send interrupt
    while (1)
    {
    	int x=3;
    	x=rand();
    	//int num=rand();
    	 GPIO_A->GPIO_INTMASK=0xF00F; //allow all GPIO send interrupt
        GPIO_A->OUTPUT=0b1110001111111111;
        GPIO_A->OUTPUT_ENABLE=0x0000F0FF;

       // Delay(5);

    }

}

void TimerISP()
{
#ifdef USE_MTIME
	uint64_t mtime_calc;
    mtime_calc=GetMTimeCnt()+(SYS_FREQ/TIM_TRIG_FREQ);
    SetMTimeCmp(mtime_calc);
#else
    ClrSystickInt();
#endif
	GPIO_A->OUTPUT = ~(GPIO_A->OUTPUT);
    anl_printf("Hello Tick!\r\n");
    return;
}

void SoftISP()
{

}
void UART1_ISP()
{
	char recv_value;
    while(uart_GetEvent(UART,UartRxVld))
    {
        uart_write(UART,uart_read(UART));
    }
    uart_ClrEvent(UART,UartRxBufFull | UartRxBufHfFull);
    ClrIntEvent(UART1_INTSRC);
}

void GPIO_ISP()
{
	i++;
	GPIO_A->OUTPUT=i;
	GPIO_A->GPIO_INTMASK=0xF00F;
	Delay(5);

    ClrIntEvent(GPIO_INTSRC);
}
void ExternalISP()
{
    uint32_t temp;
    temp=GetIntEvent();
    if(temp&UART1_INTSRC)
        UART1_ISP();
    if(temp&GPIO_INTSRC)
        GPIO_ISP();
    else
    {
        anl_printf("UNKNOWN INT SRC! SRC= 0x%x",temp);
        while(1);
    }
}


// void ExceptionHandler(uint32_t MCAUSE)
// {
//     anl_printf("R.I.P.! MCAUSE = 0x%x",MCAUSE);
//     while(1);
// }
