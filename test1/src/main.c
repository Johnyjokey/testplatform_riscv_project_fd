#include "core.h"
#define USE_MTIME
#include "uart.h"
#include "gpio.h"
#include "anl_printf.h"
#include "interrupt.h"
#ifdef USE_MTIME
	#include "mtime.h"
//#include <stdlib.h>
#else
	#include "systick.h"
#endif
static char sys_banner[] = {"- Anlogic eMCU buildtime [" __TIME__" " __DATE__ "] " "rev 1.0\r\n"};
//THIS DEMO IS FOR SYSTICK SYSTEM
#define SYS_FREQ 75000000
#define UART_BAUD 115200
#define GPIO_INTSRC 0x04
#define UART1_INTSRC 0x01
#define TIM_TRIG_FREQ 1 // 1 trig per second


//int state=0;




int i=1;
uint8_t getdata[32]={0xaa,0xaa,0xaa,0xaa,0x14};

int main()
{

    uint8_t data1[32]={0},data2;
    uint8_t data[32]={0x01,0x00,0x00,0x0e,0x14};


    uint64_t mtime_calc;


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
    GPIO_A->OUTPUT_ENABLE=0x000000FF;

    GPIO_A->OUTPUT=0b00010000000;//m_sc拉高


    uint8_t senddata[64]={
    		0x00,0x5a,0xa5,
    		0x00,0x00,
			0x80,0x03,
			0x00,0x00,0x00,0x04,
			0x01,0x02,0x03,0x04,
			0x00,0x00

    };//{0x00,0x5a,0xa5,0x00,0x00,0x80,0x02,0x00,0x00,0x00,0x01,0x2b,0x00,0x00};
    GPIO_A->GPIO_INTMASK=0b10000;
    while (1)
    {
    	GPIO_A->OUTPUT=0b00010000000;//m_sc拉高
    	GPIO_A->OUTPUT_ENABLE=0xcd;


    	//reg_write(0x07,0xaabb,data1);
    	//reg_read(0x01,data1);
    	//reg_read(0x02,data1);


    	GetCmd();
    	//spi_s_s(senddata);
    	//spi_s_s(data);



    	//spi_m_r();
    	/*


    	if(state==0)
    	{
    		spi_s_r(data);
    		//spi_s_s(0xaa);
    		//state=1;

    	}
    	else if(state==1)
    	{
    		spi_s_s(data);


    		//state=2;

    	}
    	else if(state==2)
    	{

    		state=0;



    	}
    	else if(state==3)
    	{
    		spi_s_s(data[2]);

    	}
    	else if(state==4)
    	{
    		spi_s_s(data[3]);

    		//spi_s_s(data2);

    	}
    	else if(state==5)
    	{
    		spi_s_s(data[4]);

    	}
    	else if(state==6)
    	{
    		spi_s_s(data[5]);

    	}
    	else if(state==7)
    	    	{
    	    		spi_s_s(0xbb);

    	    	}
    	else if(state==8)
    	    	{

    	    		state=0;
    	    	}*/


    	//spi_m_s(data,5);
    	//spi_m_r(data1,6);







    	//data=spi_s_r();



    	//spi_m_s(0xaa);
    	//GPIO_A->OUTPUT=0b00100000000;
    	//Delay(1);
    	//GPIO_A->OUTPUT=0b00000000000;
    	//Delay(1);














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
	//GPIO_A->OUTPUT_ENABLE=0x00000001;


	//spi_s_r(getdata);
	GetCmd();
	//spi_s_s(getdata);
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
