#include "nvic.h"

void nvic_enable(IRQn_Type IRQn){
    /* 
    Interrupt numbers 0 - 31 are mapped to ISER[0] and 32 - 63 are mapped
    to ISER[1], we only have 44 Interrupt numbers, so we don't care about 45 - 63.
    */
    if(IRQn >= SUPC_IRQn && IRQn <= TC4_IRQn)
        NVIC->ISER[0] |= (1U << IRQn);
    else if (IRQn >= TC5_IRQn && IRQn < PERIPH_COUNT_IRQn)
        NVIC->ISER[1] |= (1U << (IRQn - 32));
}

void nvic_disable(IRQn_Type IRQn){
    /*
    Same case with interrupt enable.
    */
    if(IRQn >= SUPC_IRQn && IRQn <= TC4_IRQn)
        NVIC->ICER[0] = (1U << IRQn);
    else if (IRQn >= TC5_IRQn && IRQn < PERIPH_COUNT_IRQn);
        NVIC->ICER[1] = (1U << (IRQn - 32));
}

void nvic_setpriority(IRQn_Type IRQn, uint32_t priority){
    /*
    We can access IPRs like this since they are declared as 8 bit integer arrays.
    Only 4 bits are used MSB - bit 4, meaning that if we were to assign to the IP[IRQn]
    the priority number immediatelly we would not see the last 4 bits and get a wrong number, so we shift 4 to the left.
    */

    NVIC->IP[IRQn] = (priority & 0XF) << 4;
}