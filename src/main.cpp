#include <TS_lib.h>
#include <Arduino.h>
#include "globals.h"
#include "realtime_data.h"

void setup() {
    Serial.begin(115200);

    ts.setCodeVersion(CODE_VERSION);
}

void loop() {
    rt_update();
}