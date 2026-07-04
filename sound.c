#include "sound.h"
#include "tc.h"

void sound_init(void){
    PMC->PMC_PCER0 |= (1U << ID_PIOC); //enable the appropriate PIO on PMC using PMC_PCER
    PIOC->PIO_WPMR = (0 << 0) | (0x50494F << 8);; //allow PIO registers to be written using PIO_WPMR
    PIOC->PIO_PDR |= PIO_PDR_P25; //configure the appropriate pin to be controlled by a peripheral (not PIO) using PIO_PDR
    PIOC->PIO_OER |= PIO_OER_P25; //enable pin as output using PIO_OER
    PIOC->PIO_ABSR |= PIO_ABSR_P25;//select the right peripheral (A or B) by using PIO_ABSR
}
void sound_start(uint16_t f, uint8_t v){
    uint32_t T = 0;
    uint8_t D = 0;

    if(f >= 20 && f <=20000)
        T = 42000000/f;
    if(v >= 0 && v <= 100)
        D = v;

    tc_pwm_init(TC2, 0, T, D);
    tc_enable(TC2, 0);
}
void sound_stop(void){
    tc_disable(TC2, 0);
}
void sound(uint16_t f, uint8_t v, uint32_t ms){
    tc_init(TC2, 1, 0xFFFFFFFF);
    tc_enable(TC2, 1);

    sound_start(f, v);
    tc_spinus(TC2, 1, ms * 1000);
    sound_stop();
    tc_disable(TC2, 1);
}
