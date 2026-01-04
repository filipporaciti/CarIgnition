#include <Arduino.h>
#include "globals.h"

// *******************
volatile unsigned long teeth_number = 0;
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
    teeth_number++;
    rt_data.crankTeeth = teeth_number;
}