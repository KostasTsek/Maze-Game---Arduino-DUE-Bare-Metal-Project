#include "system/sam3x8e.h"
#include "spi.h"
#include "tc.h"

void spi_init(void){
    PMC->PMC_PCER0 |= (1U << ID_PIOA);
    PMC->PMC_PCER0 |= (1U << ID_PIOB);
    PMC->PMC_PCER0 |= (1U << ID_PIOC);
    PMC->PMC_PCER0 |= (1U << ID_PIOD);

    PIOA->PIO_PER |= PIO_PA28 | PIO_PA16;
    PIOB->PIO_PER |= PIO_PB27;
    PIOC->PIO_PER |= PIO_PC21 | PIO_PC23;
    PIOC->PIO_PER |= PIO_PC22;
    PIOD->PIO_PER |= PIO_PD7;

    PIOA->PIO_OER |= PIO_PA28;
    PIOB->PIO_OER |= PIO_PB27;
    PIOC->PIO_OER |= PIO_PC21;
    PIOC->PIO_OER |= PIO_PC22;
    PIOD->PIO_OER |= PIO_PD7;
}

void spi_setcs(uint32_t cs){//enable/disable display
    if(cs==0){
        PIOA->PIO_CODR = PIO_PA28;//pull low
    }else{
        PIOA->PIO_SODR = PIO_PA28; //pull high
    }
}

void spi_writebit(uint8_t byte){
    PIOB->PIO_CODR = PIO_PB27;

    if(byte){// if byte is 0 then bit is 0, otherwise bit=1.
        PIOD->PIO_SODR = PIO_PD7; //Preparing the MISO.
    }else{
        PIOD->PIO_CODR = PIO_PD7;
    }

    tc_spinus(TC0, 0, 1);

    PIOB->PIO_SODR = PIO_PB27;

    tc_spinus(TC0, 0, 1);
}

void spi_writebyte(uint8_t data){// write a byte, MSB first
    for (int i = 7; i >= 0; i--){
        spi_writebit((data >> i) & 0x01);
    }
}

void spi_write(uint8_t *buf, uint32_t len){//write a buf array of len bytes
    for (uint32_t i = 0; i < len; i++){
        spi_writebyte(buf[i]);
    }
}
