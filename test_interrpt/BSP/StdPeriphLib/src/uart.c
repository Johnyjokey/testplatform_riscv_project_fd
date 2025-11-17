
#include "uart.h"
#include <stdint.h>
void uart_applyConfig(Uart_Reg *reg, Uart_Config *config)
{
	uint32_t reg_config=0;

	reg_config = 	(config->BaudDivider 		& 0x00003FFF)
	| 				((config->Stop 				& 0x03)<<14)
	| 				((config->Parity 			& 0x03)<<16)
	| 				((config->TxFifoEnable 		& 0x01)<<18)
	| 				((config->RxFifoEnable 		& 0x01)<<19)
	| 				((config->Event_TxBufEmpty 	& 0x01)<<24)
	| 				((config->Event_RxBufValid 	& 0x01)<<25)
	| 				((config->Event_TxFifoHalfEmpty & 0x01)<<26)
	| 				((config->Event_RxFifoHalfFull  & 0x01)<<27)
	| 				((config->Event_ParityCheckFail & 0x01)<<28)
	| 				((config->IntEnable 			& 0x01)<<31);
	reg->TRX_CONFIG = reg_config;
	return;
}

void uart_print(const char*str,Uart_Reg *reg)
{
	while(*str){
		uart_write(reg,*str);
		str++;
	}
	return;
}