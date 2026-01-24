#include "crank.h"
#include <Arduino.h>
#include "globals.h"

// *******************
volatile unsigned long rpm_teeth_number = 0;
volatile uint8_t teeth_number = 0; // from 0 to p1.crankTeeth-p1.crankMissingTeeth-1
volatile unsigned long prev_teeth_t = 0;
volatile unsigned long old_teeth_delta = 0;
unsigned long old_rpm_t = 0;
volatile bool coil_check = false;
volatile unsigned long coil_t = 0;
volatile bool skipCycles_check = true;
volatile uint8_t n_skipCycles = 0;
volatile bool sparkOn_check = false;
volatile long real_ang = 0;
volatile unsigned long teeth_t = 0;
long step_ang = 0;
// -------------------
void ISR_Crank();
void coilPowerOn();
void coilPowerOff();
long calcAng(long n);
uint8_t calcAdv();

void crank_sparkCheck();
void crank_missingTeethCheck();
// *******************

void setCrankInterrupt(void) {
    attachInterrupt(digitalPinToInterrupt(INTERR_PIN_CRANK), ISR_Crank, FALLING);
}

void updateCrank(void) {
    unsigned long t_millis = millis();

    if (t_millis - old_rpm_t >= RPM_TIME_UPDATE) {
        noInterrupts();

        rt_data.rpm = ((float)rpm_teeth_number / ((float)p1.crankTeeth-(float)p1.crankMissingTeeth)) * (1000.0/(float)RPM_TIME_UPDATE) * 60.0;
        rpm_teeth_number = 0;
        old_rpm_t = t_millis;
        
        interrupts();
    }

    if (sparkOn_check && rt_data.running) {
        noInterrupts();

        unsigned long elapsed = micros() - prev_teeth_t;
        long time_ang = map(elapsed, 0, teeth_t, 0, step_ang);
        long current_ang = real_ang + time_ang;

        interrupts();
        
        if (current_ang == 0 || current_ang == 1) {
            coilPowerOn();
            sparkOn_check = false;
        }
    }

    if (coil_check && (t_millis-coil_t) >= p1.sparkDuration) {
        coilPowerOff();
    }
}


void ISR_Crank() {
    noInterrupts();
    teeth_number++;
    rpm_teeth_number++;

    crank_missingTeethCheck();
    crank_sparkCheck();
   
    rt_data.crankTeeth = teeth_number;
    step_ang = calcAng(1); // update (if change p1.crankTeeth)
    interrupts();
}

void crank_missingTeethCheck() {
    unsigned long t_micros = micros();
    unsigned long teeth_delta = t_micros - prev_teeth_t;
    prev_teeth_t = t_micros;
    if (teeth_delta*0.7 > old_teeth_delta) {
        n_skipCycles++;

        // if number of teeth is wrong then...
        if (teeth_number != (uint8_t)(p1.crankTeeth-p1.crankMissingTeeth)) { // crankTeeth should be always higher than missingTeeths
            if (!skipCycles_check) rt_data.synccnt++;
            skipCycles_check = true;
            n_skipCycles = 0;
        }
        
        teeth_number = 0;
        if (n_skipCycles >= p1.crankSkipCycles) skipCycles_check = false;
    } else {
        teeth_t = teeth_delta; // update teeth_t if not missing teeth
    }
    
    old_teeth_delta = teeth_delta;
}

void crank_sparkCheck() {
    rt_data.sparkAdvance = calcAdv();
    real_ang = calcAng(teeth_number) - p1.crankTrigAng + rt_data.sparkAdvance;
    if (!skipCycles_check && (real_ang+step_ang) >= 0 && (real_ang+step_ang) < step_ang) {  // start to check one teeth before
        sparkOn_check = true;
    }
}

long calcAng(long n) {
    return map(n, 0, p1.crankTeeth, 0, 360);
}

void coilPowerOn() {
    coil_check = true;
    digitalWrite(PIN_COIL1, HIGH);
    digitalWrite(PIN_COIL2, HIGH);

    coil_t = millis();
}

void coilPowerOff() {
    coil_check = false;
    digitalWrite(PIN_COIL1, LOW);
    digitalWrite(PIN_COIL2, LOW);
}

uint8_t calcAdv() {
    for (uint8_t i=0; i<(10-1); i++) {
        if (rt_data.rpm >= p1.sparkAdvance_rpm[i] && rt_data.rpm <= p1.sparkAdvance_rpm[i+1]) {
            return map(rt_data.rpm, p1.sparkAdvance_rpm[i], p1.sparkAdvance_rpm[i+1], p1.sparkAdvance_deg[i], p1.sparkAdvance_deg[i+1]);
        }
    }
    return 0;
}