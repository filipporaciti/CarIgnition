#pragma once

#include <Arduino.h>

struct realtime_data {
    uint32_t    millisecond;
    uint32_t    cyclesPerSecond;
    uint8_t     running;
    uint16_t    rpm;
    uint8_t     tps;
    uint8_t     crankTeeth;
    uint8_t     synccnt;
    uint8_t     sparkAdvance;
};

// **************************

struct page1 {
    uint8_t     crankTeeth;
    uint8_t     crankMissingTeeth;
    int16_t     crankTrigAng;
    uint8_t     crankSkipCycles;
    uint8_t     sparkDuration;

    uint8_t     tpsMin;
    uint8_t     tpsMax;

    uint16_t    rpmMaxLimit;
    uint16_t    rpmDangerLimit;
    uint16_t    rpmWarningLimit;
    uint16_t    rpmOscillationLimit;

    uint16_t    sparkAdvance_rpm[10];
    uint8_t     sparkAdvance_deg[10];
};