#include "core.h"
#include "delay.h"
#include "uart.h"
#include "spi.h"
#include "spi_flash.h"
#include "anl_printf.h"
#include "interrupt.h"
#include <stdint.h>
//#define TEST_LARGE_FLASH
#ifdef TEST_LARGE_FLASH
	#define TEST_32B_ACCESS
#endif
static char sys_banner[] = {"- Anlogic eMCU buildtime [" __TIME__" " __DATE__ "] " "rev 1.0\r\n"};
//THIS DEMO IS FOR SYSTICK SYSTEM
#define SYS_FREQ 48000000
#define UART_BAUD 115200
//test Start at the 5MiB of bit stream Flash

void flash_dump_page(unsigned int address,unsigned int length)
{
	int cnt,temp;
	flash_start_read(address);
	Spi_sendbyte(FLASH_SPI,0xff);
	for(cnt=0;cnt<length;cnt++)
	{
		Spi_sendbyte(FLASH_SPI,0xff);
		anl_printf("%x\t",Spi_recvbyte(FLASH_SPI));
		if(cnt%16==15)
		    anl_printf("\r\n");
		//temp+=(Spi_recvbyte(FLASH_SPI)!=0xff);
	}
	flash_end_read();
}

void Flash_RwTest(unsigned int address){
    unsigned int i=0;
    unsigned short tx_buf[128];
    for(i=0;i<128;i++)
    	tx_buf[i]=(unsigned short)i;
    if(flash_chk_empty(address,65536)){
    	anl_printf("Page not empty! We needs to erase page first!\r\n");
        winbond_flash_write_enable();
    	winbond_flash_64k_erase(address);
    	winbond_flash_wait_busy();
    }
    else{
    	anl_printf("Page already empty! proceed directly write!\r\n");
    }
    //for(i=0;i<1;i++){
        winbond_flash_write_enable();
    	flash_sector_program(address,(unsigned char *)tx_buf,256);
    	winbond_flash_wait_busy();
    	if(flash_verify(address,(unsigned char *)tx_buf,256)){
    		anl_printf("FATAL:Sector%d verify failed @0x%x!\r\n",i,address);
    		flash_dump_page(address,256);
    		while(1);
    	}
    	else{
    		anl_printf("Sector%d verify OK!\r\n",i);
    	}
    //}
    anl_printf("Program finished\r\n");
}

void winbond_dump_scrs()
{
    unsigned char i;
    for(i=1;i<=3;i++)
        anl_printf("SCR%d=0x%x\t",i,winbond_flash_get_scrs(i));
    anl_printf("\r\n");
}

int main()
{
    unsigned int i=0,j,temp,crc32,bin_length;
    //Tx buffer
    UART->TRX_CONFIG=0x020C0000+(SYS_FREQ/UART_BAUD);//UART INT OFF
    Spi_init(SPI,0x000f); //polling-based SPI,1/4 of sysclk
    unsigned int jedec_id;
    anl_printf("---------------------------------------------------------------- \r\n");
    anl_printf("- SoftCore Demo     : RISCV(Freq 133MHz 8K I$ + 8K D$ RV32-IM )- \r\n");
    anl_printf("- Hardware Platform : PH1A90SBG484  Milianke AP106 EVB         - \r\n");
    anl_printf("- TD Ver.           : TD 5.6.2(70022)                          - \r\n");
    anl_printf("- OS+Build+Debug    : Windows, OpenOCD + Riscv-none-embed.     - \r\n");
    anl_printf("- Demo Case         : Software Flash read/write Demo           - \r\n");
    anl_printf(sys_banner);
    anl_printf("---------------------------------------------------------------- \r\n");

    //Detect The existence of Flash using JEDEC 0x9F command
    //Note: Cypress/Ateml/Hynix does not support JEDEC ID
    jedec_id=flash_read_jedec_id();
    if(jedec_id==0 || jedec_id==0x00FFFFFF)
    	anl_printf("Error! Flash JEDEC ID did not detected! Proceed anyway\r\n");
    else
    	anl_printf("Flash JEDEC ID Found! JEDEC ID: 0x%x\r\n",jedec_id);
    anl_printf("Original SCR: ");winbond_dump_scrs();

    anl_printf("Test R/W sector <16MB Region at 24bit mode\r\n");
    //winbond_exit_32b_mode();
    winbond_dump_scrs();
    Flash_RwTest(0x0E00000); //@14MiB

#ifdef TEST_LARGE_FLASH
    anl_printf("Test R/W sector >16MB Region at 24bit mode\r\n");
    winbond_dump_scrs();
    Flash_RwTest(0x1400000); //@20MiB
    anl_printf("Test R/W sector <16MB Region at 32bit mode\r\n");
    winbond_enter_32b_mode();
    winbond_dump_scrs();
    Flash_RwTest(0x0E00000); //@7MiB
    anl_printf("Test R/W sector >16MB Region at 32bit mode\r\n");
    winbond_dump_scrs();
    Flash_RwTest(0x1400000); //@20MiB

    anl_printf("Now Test write ADP bit\r\n");
    anl_printf("Original: ");winbond_dump_scrs();
    winbond_flash_set_scrs(3,winbond_flash_get_scrs(3)|0x02,1);
    winbond_flash_wait_busy();
    anl_printf("Post-write: ");winbond_dump_scrs();
    winbond_exit_32b_mode();
    anl_printf("Post-exit 32bit: ");winbond_dump_scrs();
    winbond_flash_reset();Delay(100000);
    anl_printf("Post-reset: ");winbond_dump_scrs();
    anl_printf("Test R/W sector <16MB Region at (auto detect) 32bit mode\r\n");
    temp=winbond_get_access_mode();
    if(temp==0)
    	winbond_enter_32b_mode();
    anl_printf("ADP=%d ADS=%d\r\n",temp>>1,temp&0x01);
    temp=winbond_get_access_mode();
    anl_printf("ADP=%d ADS=%d\r\n",temp>>1,temp&0x01);
    Flash_RwTest(0x0E00000); //@14MiB
    anl_printf("Test R/W sector >16MB Region at (auto detect) 32bit mode\r\n");
    Flash_RwTest(0x1400000); //@20MiB

    anl_printf("Test R/W sector <16MB Region at (forced) 24bit mode\r\n");
    winbond_exit_32b_mode();
    temp=winbond_get_access_mode();
    anl_printf("ADP=%d ADS=%d\r\n",temp>>1,temp&0x01);
    Flash_RwTest(0x0E00000); //@14MiB
    anl_printf("Test R/W sector >16MB Region at (forced) 24bit mode\r\n");
    Flash_RwTest(0x1400000); //@20MiB

    anl_printf("Now Test reset ADP bit\r\n");
    anl_printf("Original: ");winbond_dump_scrs();
    winbond_flash_set_scrs(3,(winbond_flash_get_scrs(3)&0xfd),1);
    winbond_flash_wait_busy();
    anl_printf("Post-write: ");winbond_dump_scrs();
    winbond_exit_32b_mode();
    anl_printf("Post-exit 32bit: ");winbond_dump_scrs();
    winbond_flash_reset();Delay(100000);
    anl_printf("Post-reset: ");winbond_dump_scrs();
#endif
    //supposedly, this part should not happen in reality
    anl_printf("Demo program finished!");

    while(1);
}



void TimerISP()
{

	uint32_t current_sp;
	asm(
	  "add %[dest] ,sp,x0"
	  :[dest]"=r"(current_sp)
	  );
	SoS_Handler((uint32_t *) current_sp);

    return;
}
void SoftISP()
{
	uint32_t current_sp;
	asm(
	  "add %[dest] ,sp,x0"
	  :[dest]"=r"(current_sp)
	  );
	SoS_Handler((uint32_t *) current_sp);
    return;
}
void ExternalISP()
{
	uint32_t current_sp;
	asm(
	  "add %[dest] ,sp,x0"
	  :[dest]"=r"(current_sp)
	  );
	SoS_Handler((uint32_t *) current_sp);
    return;
}


