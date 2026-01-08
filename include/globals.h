#pragma once

#include <Arduino.h>
#include <TS_lib.h>
#include "structs.h"

#define BAUDRATE 115200

extern char CODE_VERSION[];
#define PROTOCOL_VERSION    "002"

#define INTERR_PIN_CRANK    2
#define PIN_COIL1           5
#define PIN_COIL2           6
#define PIN_TPS             A0


extern Stream *serial;

extern realtime_data rt_data;

extern page1 p1;

extern TS_lib ts;
