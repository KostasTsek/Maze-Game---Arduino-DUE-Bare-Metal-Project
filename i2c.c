#include "i2c.h"
#include "nvic.h"

typedef enum { I2C_IDLE, I2C_WRITING, I2C_READING } i2c_mode_t;

static struct{
    uint8_t         *buf;
    uint32_t         len;
    uint32_t         idx;
    uint8_t          addr;
    volatile uint8_t done;
    i2c_mode_t       mode;
} i2c_state;

void i2c_init(void){
    PMC->PMC_PCER0 |= (1U<<ID_TWI1) | (1U<<ID_PIOB);    //enable TWI1, PIOB on PMC
    PIOB->PIO_ABSR &= (~PIO_PA12 & ~PIO_PA13);          //set PA13 PA12 to alternate function A
    PIOB->PIO_PUER |= PIO_PUER_P12 | PIO_PUER_P13;      //enable pullup resitors
    PIOB->PIO_MDER |= PIO_MDER_P12 | PIO_MDER_P13;      //set to open drain
    PIOB->PIO_PDR |=  PIO_PDR_P12 | PIO_PDR_P13;        //disable everything else
    TWI1->TWI_CR |= TWI_CR_SWRST;                       //reset the peripheral
    TWI1->TWI_CR |= TWI_CR_SVDIS | TWI_CR_MSEN;         //we are the master
    TWI1->TWI_CWGR = (1U << 16) | (208U << 8) | 208U;   //set clock to 100kHz
    TWI1->TWI_IDR  = TWI_IDR_TXCOMP | TWI_IDR_NACK 
                   | TWI_IDR_RXRDY  | TWI_IDR_TXRDY;    //disable interrupts
    TWI1->TWI_SR;                                       //read status register to clear it
    return;
}

void i2c_write(uint8_t address, uint8_t *data, uint32_t len){
    TWI1->TWI_MMR = TWI_MMR_DADR(address);  // write mode

    for(uint32_t i = 0; i < len; i++){
        if(i == len - 1)
            TWI1->TWI_CR = TWI_CR_STOP;     // send STOP before last byte
        TWI1->TWI_THR = data[i];            // triggers START on first byte
        while(!(TWI1->TWI_SR & TWI_SR_TXRDY));  // wait for byte sent
        if(TWI1->TWI_SR & TWI_SR_NACK) break;   // abort on NACK
    }
    while(!(TWI1->TWI_SR & TWI_SR_TXCOMP));     // wait for bus idle
}

void i2c_read(uint8_t address, uint8_t *data, uint32_t len){
    TWI1->TWI_MMR = TWI_MMR_DADR(address) | TWI_MMR_MREAD;  // read mode

    if(len == 1){
        TWI1->TWI_CR = TWI_CR_START | TWI_CR_STOP;
    } else {
        TWI1->TWI_CR = TWI_CR_START;
    }

    for(uint32_t i = 0; i < len; i++){
        if(i == len - 1 && len > 1)
            TWI1->TWI_CR = TWI_CR_STOP;     // send STOP before last byte
        while(!(TWI1->TWI_SR & TWI_SR_RXRDY));  // wait for byte
        data[i] = TWI1->TWI_RHR;
    }
    while(!(TWI1->TWI_SR & TWI_SR_TXCOMP));     // wait for bus idle
}

void i2c_write_async(uint8_t address, uint8_t *data, uint32_t len){
    i2c_state.buf  = data;
    i2c_state.len  = len;
    i2c_state.idx  = 0;
    i2c_state.addr = address;
    i2c_state.done = 0;
    i2c_state.mode = I2C_WRITING;

    TWI1->TWI_MMR = TWI_MMR_DADR(address);  // write mode
    (void) TWI1->TWI_SR;                    // dummy read to clear flags

    TWI1->TWI_IER = TWI_IER_TXRDY | TWI_IER_TXCOMP | TWI_IER_NACK;
    nvic_enable(TWI1_IRQn);

    if(i2c_state.idx == len - 1)
        TWI1->TWI_CR = TWI_CR_STOP;
    TWI1->TWI_THR = data[i2c_state.idx++];
}

void i2c_read_async(uint8_t address, uint8_t *data, uint32_t len){
    i2c_state.buf  = data;
    i2c_state.len  = len;
    i2c_state.idx  = 0;
    i2c_state.addr = address;
    i2c_state.done = 0;
    i2c_state.mode = I2C_READING;

    TWI1->TWI_MMR = TWI_MMR_DADR(address) | TWI_MMR_MREAD;  // read mode
    (void) TWI1->TWI_SR;                                     // dummy read to clear flags

    TWI1->TWI_IER = TWI_IER_RXRDY | TWI_IER_TXCOMP | TWI_IER_NACK;
    nvic_enable(TWI1_IRQn);

    if(len == 1)
        TWI1->TWI_CR = TWI_CR_START | TWI_CR_STOP;
    else
        TWI1->TWI_CR = TWI_CR_START;
}

void TWI1_Handler(void){
    uint32_t sr = TWI1->TWI_SR;

    if(sr & TWI_SR_NACK){
        TWI1->TWI_IDR  = 0xFFFFFFFF;
        i2c_state.done = 1;
        return;
    }

    if(i2c_state.mode == I2C_WRITING){
        if(sr & TWI_SR_TXRDY){
            if(i2c_state.idx < i2c_state.len){
                if(i2c_state.idx == i2c_state.len - 1)
                    TWI1->TWI_CR = TWI_CR_STOP;
                TWI1->TWI_THR = i2c_state.buf[i2c_state.idx++];
            }
        }
        if(sr & TWI_SR_TXCOMP){
            TWI1->TWI_IDR  = 0xFFFFFFFF;
            i2c_state.done = 1;
        }
    }

    if(i2c_state.mode == I2C_READING){
        if(sr & TWI_SR_RXRDY){
            if(i2c_state.idx == i2c_state.len - 1)
                TWI1->TWI_CR = TWI_CR_STOP;
            i2c_state.buf[i2c_state.idx++] = TWI1->TWI_RHR;
        }
        if(sr & TWI_SR_TXCOMP){
            TWI1->TWI_IDR  = 0xFFFFFFFF;
            i2c_state.done = 1;
        }
    }
}

void i2c_write_async_dma(uint8_t address, uint8_t *data, uint32_t len){
    i2c_state.buf  = data;
    i2c_state.len  = len;
    i2c_state.idx  = len;
    i2c_state.done = 0;
    i2c_state.mode = I2C_WRITING;

    TWI1->TWI_MMR  = TWI_MMR_DADR(address);  // write mode
    TWI1->TWI_TPR  = (uint32_t) data;
    TWI1->TWI_TCR  = len;
    (void) TWI1->TWI_SR;

    TWI1->TWI_IER  = TWI_IER_TXBUFE | TWI_IER_TXCOMP | TWI_IER_NACK;
    TWI1->TWI_PTCR = TWI_PTCR_TXTEN;
    nvic_enable(TWI1_IRQn);
}

void i2c_read_async_dma(uint8_t address, uint8_t *data, uint32_t len){
    i2c_state.buf  = data;
    i2c_state.len  = len;
    i2c_state.done = 0;
    i2c_state.mode = I2C_READING;

    TWI1->TWI_MMR = TWI_MMR_DADR(address) | TWI_MMR_MREAD;  // read mode

    if(len <= 2){
        i2c_state.idx = 0;
        (void) TWI1->TWI_SR;
        TWI1->TWI_IER = TWI_IER_RXRDY | TWI_IER_TXCOMP | TWI_IER_NACK;
        nvic_enable(TWI1_IRQn);
        if(len == 1)
            TWI1->TWI_CR = TWI_CR_START | TWI_CR_STOP;
        else
            TWI1->TWI_CR = TWI_CR_START;
        return;
    }

    i2c_state.idx  = len - 2;
    TWI1->TWI_RPR  = (uint32_t) data;
    TWI1->TWI_RCR  = len - 2;
    (void) TWI1->TWI_SR;

    TWI1->TWI_IER  = TWI_IER_ENDRX | TWI_IER_TXCOMP | TWI_IER_NACK;
    TWI1->TWI_PTCR = TWI_PTCR_RXTEN;
    nvic_enable(TWI1_IRQn);

    TWI1->TWI_CR = TWI_CR_START;
}