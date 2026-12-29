#include <stdint.h>
extern uint32_t _sidata,_sdata,_edata,_sbss,_ebss,_estack;
int main(void);
void SVC_Handler(void); void PendSV_Handler(void); void SysTick_Handler(void);
void Reset_Handler(void){
    uint32_t *s=&_sidata,*d=&_sdata;
    while(d<&_edata)*d++=*s++;
    for(d=&_sbss;d<&_ebss;)*d++=0;
    main(); for(;;){}
}
static void Fault(void){for(;;){}}
__attribute__((section(".vectors"),used)) static void (*const vectors[16])(void)={
    (void(*)(void))&_estack,Reset_Handler,Fault,Fault,Fault,Fault,Fault,0,0,0,0,
    SVC_Handler,Fault,0,PendSV_Handler,SysTick_Handler};
