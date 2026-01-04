#include <Arduino.h>
#include "globals.h"

// *******************
volatile unsigned long teeth_number = 0;
volatile unsigned long prev_teeth_t = 0;
volatile unsigned long old_teeth_delta = 0;
// -------------------
void ISR_Crank();
// *******************

void setCrankInterrupt(void) {
    attachInterrupt(digitalPinToInterrupt(INTERR_PIN_CRANK), ISR_Crank, FALLING);
}

uint16_t updateCrank(void) {
    return 99;
}


void ISR_Crank() {
    noInterrupts();
    unsigned long t_micros = micros();
    unsigned long teeth_delta = t_micros - prev_teeth_t;
    prev_teeth_t = t_micros;
    teeth_number++;

    if (teeth_delta*0.8 > old_teeth_delta) {
        teeth_number = 1;
    }

    rt_data.crankTeeth = teeth_number;
    old_teeth_delta = teeth_delta;
    interrupts();
}