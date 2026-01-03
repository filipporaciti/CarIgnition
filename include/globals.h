#pragma once

#include <Arduino.h>
#include <TS_lib.h>
#include "structs.h"

#define BAUDRATE 115200

#define CODE_VERSION        "CarIgnition_10-2025"
#define PROTOCOL_VERSION    "002"

extern Stream *serial;

extern realtime_data rt_data;

extern page1 p1;

extern TS_lib ts;
