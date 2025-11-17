#ifndef _SPI_FLASH_H
#define _SPI_FLASH_H
#define FLASH_SPI SPI
void flash_start_read(unsigned int address);
void flash_end_read();
void flash_op_read(unsigned char *buffer, unsigned int length);
unsigned int flash_read_jedec_id();
void winbond_flash_write_enable();
short winbond_flash_get_scrs(unsigned char scr_num);
short winbond_flash_set_scrs(unsigned char scr_num,unsigned char scr_data,unsigned char nvm_enable);
char winbond_flash_64k_erase(unsigned int address);

void winbond_enter_32b_mode();
void winbond_exit_32b_mode();
unsigned char winbond_get_access_mode();
void winbond_flash_reset();
void winbond_flash_wait_busy();
char flash_chk_empty(unsigned int address,unsigned int length);
char flash_sector_program(unsigned int address,unsigned char *buf,unsigned short length);
char flash_verify(unsigned int address,unsigned char *buf,unsigned int length);
#endif
