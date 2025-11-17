#ifndef SERDES_CTRL_H_
#define SERDES_CTRL_H_

#include <stdint.h>

#define PokeSerdesCtrl(BaseAddr,Offset,Data) (*(volatile uint16_t*)(BaseAddr+(Offset<<2))) = Data
#define PeekSerdesCtrl(BaseAddr,Offset) (*(volatile uint16_t*)(BaseAddr+(Offset<<2)))



#endif
