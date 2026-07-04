#include "tc.h"

void tc_init(Tc *tc, uint8_t channel, uint32_t rc){
    uint8_t tc_id = TC_ID(tc, channel);

    if(tc_id < 32)
        PMC->PMC_PCER0 |= (1U<<tc_id);
    else
        PMC->PMC_PCER1 |= (1U<<(tc_id-32));

    tc->TC_CHANNEL[channel].TC_CMR = TC_CMR_TCCLKS_TIMER_CLOCK1 | TC_CMR_WAVE | TC_CMR_WAVSEL_UP_RC;
    tc->TC_CHANNEL[channel].TC_IDR = 0xFF; 
    tc->TC_CHANNEL[channel].TC_RC = rc;
}

void tc_enable(Tc *tc, uint8_t channel){
    tc->TC_CHANNEL[channel].TC_CCR = TC_CCR_CLKEN | TC_CCR_SWTRG;
} 

void tc_disable(Tc *tc, uint8_t channel){
    tc->TC_CHANNEL[channel].TC_CCR = TC_CCR_CLKDIS;
}

void tc_spinus(Tc *tc, uint8_t channel, uint32_t us){
    uint32_t target_ticks = us * 42;

    tc->TC_CHANNEL[channel].TC_CCR = TC_CCR_CLKEN | TC_CCR_SWTRG;

    while(tc->TC_CHANNEL[channel].TC_CV < target_ticks){

    }

    tc->TC_CHANNEL[channel].TC_CCR = TC_CCR_CLKDIS;
}

void tc_int_enable(Tc *tc, uint8_t ch, uint32_t t){
    tc->TC_CHANNEL[ch].TC_RC = t * 42; //Setting RC to 42 * t to effectively make the counter send an interrupt every t secs.
    tc->TC_CHANNEL[ch].TC_IER = TC_IER_CPCS;
}

void tc_int_disable(Tc *tc, uint8_t ch, uint32_t rc){
    tc->TC_CHANNEL[ch].TC_IDR = TC_IDR_CPCS;
    tc->TC_CHANNEL[ch].TC_RC = rc;
} 

void tc_int_ack(Tc *tc, uint8_t channel){
    uint32_t reading_val = tc->TC_CHANNEL[channel].TC_SR;
    (void) reading_val; //Gia na min klaiei o compiler.
}

void tc_pwm_init(Tc *tc, uint8_t c, uint32_t T, uint8_t D){
    tc_init(tc, c, T);

    tc->TC_CHANNEL[c].TC_CMR |= TC_CMR_ACPA_SET | TC_CMR_ACPA_CLEAR; //ACPA_SET flag sets output pin to high when CV == RA and ACPA_CLEAR sets it to low when CV reaches RC.

    tc->TC_CHANNEL[c].TC_RC = T;
    tc->TC_CHANNEL[c].TC_RA = (T * D) / 100;
}

uint8_t TC_ID(Tc *tc, uint8_t channel){
    int calc_id;
    if(tc == TC0) calc_id = 0;
    else if(tc == TC1) calc_id = 1;
    else if(tc == TC2) calc_id = 2;

    return 27 + calc_id*3 + channel;
}