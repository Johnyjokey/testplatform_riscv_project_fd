#include <stdint.h>


void irqCallback()
{
  uint32_t temp,current_sp;
  asm(
      "csrr %[dest] , mcause"
      :[dest]"=r"(temp)
      );  
  asm(
      "add %[dest] ,sp,x0"
      :[dest]"=r"(current_sp)
      );
    if(temp&0x80000000)
    {
      if(temp==0x80000003)
        SoftISP();
      else if(temp==0x80000007)//filter out timer int
        TimerISP();
      else if(temp==0x8000000B)//filter out External int
        ExternalISP();
    }
    else ExceptionHandler((uint32_t *)current_sp);
};

/*
//These are just user definded function templates
void TimerISP()
{
  return;
}
void SoftISP()
{
	return;
}
void ExternalISP()
{
	return;
}
*/
void ExceptionHandler(uint32_t *current_sp)
{
  SoS_Handler(current_sp);
    //anl_printf("R.I.P.! MCAUSE = 0x%x",MCAUSE);
    //while(1);
}

void SoS_Handler(uint32_t *current_sp)
{
    uint32_t mcause,mepc,cnt;
    uint8_t reg_num[16]={ 1,5,6,7,
                          10,11,12,13,
                          14,15,16,17,
                          28,29,30,31};
    anl_printf("Core is DEAD!\r\n");
    asm(
        "csrr %[dest] , mcause"
        :[dest]"=r"(mcause)
        );
    anl_printf("MCAUSE is 0x%x\r\n",mcause);
    asm(
        "csrr %[dest] , mepc"
        :[dest]"=r"(mepc)
        );
    anl_printf("MEPC is 0x%x\r\n",mepc);
    anl_printf("Dump Caller saved regs in stack 0x%x:\r\n",(uint32_t)current_sp);
    for(cnt=0;cnt<16;cnt++){
      anl_printf("X%d\t= 0x%x\t",reg_num[cnt],*(current_sp+(15-cnt)));
      if(cnt%4==3)
        anl_printf("\r\n");
    }
    anl_printf("Dump Context above and below breakpoint 0x%x\r\n",mepc);
    uint32_t *context_dump=(uint32_t *)((mepc-(15*4))&0xFFFFFFFC);
    for(cnt=0;cnt<32;cnt++){
      anl_printf("0x%x\t= 0x%x\t",context_dump,*context_dump);
      context_dump++;
      if(cnt%4==3)
        anl_printf("\r\n");
    }
    anl_printf("Dump Stack from break point: 0x%x\r\n",current_sp);
    context_dump=current_sp;
    for(cnt=0;cnt<32;cnt++){
      anl_printf("0x%x\t= 0x%x\t",context_dump,*context_dump);
      context_dump++;
      if(cnt%4==3)
        anl_printf("\r\n");
    }
    anl_printf("Debug Rpt End, R.I.P.\r\n");
    while(1);
};