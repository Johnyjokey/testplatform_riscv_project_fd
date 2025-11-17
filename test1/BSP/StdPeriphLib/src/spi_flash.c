#include "core.h"
#include "spi.h"
#include "spi_flash.h"
#include <stdint.h>
unsigned char is_32b_mode=0;

void flash_start_read(unsigned int address)
{
	if(address<=0x00FFFFFF && (is_32b_mode==0))
	{
		Spi_devsel(FLASH_SPI,0x00000000);
		Spi_sendbyte(FLASH_SPI,0x03);
		Spi_sendbyte(FLASH_SPI,(char)(address>>16));
		Spi_sendbyte(FLASH_SPI,(char)(address>>8));
		Spi_sendbyte(FLASH_SPI,(char)(address));
	}
	else{
		Spi_devsel(FLASH_SPI,0x00000000);
		Spi_sendbyte(FLASH_SPI,0x13);
		Spi_sendbyte(FLASH_SPI,(char)(address>>24));
		Spi_sendbyte(FLASH_SPI,(char)(address>>16));
		Spi_sendbyte(FLASH_SPI,(char)(address>>8));
		Spi_sendbyte(FLASH_SPI,(char)(address));
	}
}
void flash_end_read()
{
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
}
void flash_op_read(unsigned char *buffer, unsigned int length)
{
	int i;
	for(i=0;i<length;i++){
		Spi_sendbyte(FLASH_SPI,0xFF);//send dummy byte to shift in
		buffer[i]=Spi_readbyte(FLASH_SPI);
	}
}
unsigned int flash_read_jedec_id()
{
	unsigned int jedec_id=0,i=0;
	Spi_devsel(FLASH_SPI,0x00000000);
	Spi_sendbyte(FLASH_SPI,0x9f);
	for(i=0;i<4;i++){
		jedec_id=(jedec_id<<8)+Spi_readbyte(FLASH_SPI);
	}
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
	return jedec_id;
}

void winbond_flash_write_enable()
{
	Spi_devsel(FLASH_SPI,0x00000000);
	Spi_sendbyte(FLASH_SPI,0x06);
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
}

short winbond_flash_get_scrs(unsigned char scr_num) //1/2/3
{
	unsigned char temp;
	const unsigned char scr_cmd[3]={0x05,0x35,0x15};
	if(scr_num>=1 && scr_num<=3){

		Spi_devsel(FLASH_SPI,0x00000000);
		Spi_sendbyte(FLASH_SPI,scr_cmd[scr_num-1]);
		temp=Spi_readbyte(FLASH_SPI);
		Spi_devsel(FLASH_SPI,0xFFFFFFFF);
		return temp;
	}
	else{
		return -1;
	}
}

short winbond_flash_set_scrs(unsigned char scr_num,unsigned char scr_data,unsigned char nvm_enable) //1/2/3
{
	unsigned char temp;
	const unsigned char scr_cmd[3]={0x01,0x31,0x11};
	if(nvm_enable)
		winbond_flash_write_enable();
	if(scr_num>=1 && scr_num<=3){
		Spi_devsel(FLASH_SPI,0x00000000);
		Spi_sendbyte(FLASH_SPI,scr_cmd[scr_num-1]);
		Spi_sendbyte(FLASH_SPI,scr_data);
		Spi_devsel(FLASH_SPI,0xFFFFFFFF);
		return 0;
	}
	else{
		return -1;
	}
}

char winbond_flash_64k_erase(unsigned int address)
{
	if(address & 0x0000FFFF)
		return -1;
	else{
		if(address & 0xFF000000 | is_32b_mode)
			{
				Spi_devsel(FLASH_SPI,0x00000000);
				Spi_sendbyte(FLASH_SPI,0xDC);
				Spi_sendbyte(FLASH_SPI,(char)(address >>24)&0xFF);
				Spi_sendbyte(FLASH_SPI,(char)(address >>16)&0xFF);
				Spi_sendbyte(FLASH_SPI,0x00);
				Spi_sendbyte(FLASH_SPI,0x00);
				Spi_devsel(FLASH_SPI,0xFFFFFFFF);
				return 0;
			}
		else
			{
				Spi_devsel(FLASH_SPI,0x00000000);
				Spi_sendbyte(FLASH_SPI,0xd8);
				Spi_sendbyte(FLASH_SPI,(char)(address >>16)&0xFF);
				Spi_sendbyte(FLASH_SPI,0x00);
				Spi_sendbyte(FLASH_SPI,0x00);
				Spi_devsel(FLASH_SPI,0xFFFFFFFF);
				return 0;
			}
	}
}

void winbond_enter_32b_mode()
{
	Spi_devsel(FLASH_SPI,0x00000000);
	Spi_sendbyte(FLASH_SPI,0xb7);
	is_32b_mode=1;
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
	
}

void winbond_exit_32b_mode()
{
	Spi_devsel(FLASH_SPI,0x00000000);
	Spi_sendbyte(FLASH_SPI,0xe9);
	is_32b_mode=1;
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
}
//THIS IS WINBOND 32biyt accessable devices ONLY!!!!
//请注意：winbond并未保证在小容量器件中该SCR状�?�位复位后的值，在小容量器件中使用该函数获得访问模式可能导致概率性访问失败！！！！！

unsigned char winbond_get_access_mode()
{
	unsigned char temp;
	temp=winbond_flash_get_scrs(3) &0x03;
	is_32b_mode=temp&0x01;
	return temp;
}

void winbond_flash_reset()
{
	Spi_devsel(FLASH_SPI,0x00000000);
	Spi_sendbyte(FLASH_SPI,0x66);
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
	Spi_devsel(FLASH_SPI,0x00000000);
	Spi_sendbyte(FLASH_SPI,0x99);
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
}


char flash_sector_program(unsigned int address,unsigned char *buf,unsigned short length)
{
	short temp=0;
	if(address & 0xFF000000 | is_32b_mode){ //32b address mode
		Spi_devsel(FLASH_SPI,0x00000000);
		Spi_sendbyte(FLASH_SPI,(is_32b_mode)?0x02:0x12);
		Spi_sendbyte(FLASH_SPI,(char)(address >>24)&0xFF);
		Spi_sendbyte(FLASH_SPI,(char)(address >>16)&0xFF);
		Spi_sendbyte(FLASH_SPI,(char)(address >>8)&0xFF);
		Spi_sendbyte(FLASH_SPI,(char)address & 0xff);
		for(temp=0;temp<length;temp++)
			Spi_sendbyte(FLASH_SPI,*(buf+temp));
		Spi_devsel(FLASH_SPI,0xFFFFFFFF);
	}
	else{	//24b address mode
		Spi_devsel(FLASH_SPI,0x00000000);
		Spi_sendbyte(FLASH_SPI,0x02);
		Spi_sendbyte(FLASH_SPI,(char)(address >>16)&0xFF);
		Spi_sendbyte(FLASH_SPI,(char)(address >>8)&0xFF);
		Spi_sendbyte(FLASH_SPI,(char)address & 0xff);
		for(temp=0;temp<length;temp++)
			Spi_sendbyte(FLASH_SPI,*(buf+temp));
		Spi_devsel(FLASH_SPI,0xFFFFFFFF);
	}
	return 0;
}

void winbond_flash_wait_busy()
{
	unsigned char temp;
	Spi_devsel(FLASH_SPI,0x00000000);
	Spi_sendbyte(FLASH_SPI,0x05);
	do{
		temp=Spi_readbyte(FLASH_SPI);
	}while(temp&0x01);
	Spi_devsel(FLASH_SPI,0xFFFFFFFF);
}

char flash_chk_empty(unsigned int address,unsigned int length)
{
	int cnt,temp=0;
	flash_start_read(address);
	for(cnt=0;cnt<length;cnt++)
	{
		if(Spi_readbyte(FLASH_SPI)!=0xff){
			temp=1;
			break;
		}
	}
	flash_end_read();
	if(temp!=0)
		return -1;
	else
		return 0;
}

char flash_verify(unsigned int address,unsigned char *buf,unsigned int length)
{
	int cnt,temp=0;
	flash_start_read(address);
	for(cnt=0;cnt<length;cnt++)
	{
		temp+=(Spi_readbyte(FLASH_SPI)!=*(buf+cnt));
	}
	flash_end_read();
	if(temp!=0)
		return -1;
	else
		return 0;
}
