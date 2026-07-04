#include "led.h"

void led_init(){
        PMC->PMC_PCER0 |= (1U<<ID_PIOB);           //enable PIO B on PMC
        PIOB->PIO_PER = PIO_PB25;                  //configure pin for PIO control(not peripheral)
        PIOB->PIO_OER = PIO_PB25;                  //enable pin as output
        led_off();
}

void led_on(){
	PIOB->PIO_SODR = PIO_PB25;
}

void led_off(){
        PIOB->PIO_CODR = PIO_PB25;
}
