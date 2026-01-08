#include <TS_lib.h>
#include <Arduino.h>
#include "globals.h"
#include "realtime_data.h"
#include "crank.h"

void setup() {
    Serial.begin(115200);

    pinMode(PIN_TPS, INPUT_PULLUP);
    pinMode(INTERR_PIN_CRANK, INPUT_PULLUP);
    pinMode(PIN_COIL1, OUTPUT);
    pinMode(PIN_COIL2, OUTPUT);

    setCrankInterrupt();

    ts.setCodeVersion(CODE_VERSION);
}

void loop() {
    rt_update();
}