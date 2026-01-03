#include <TaskScheduler.h>
#include <Arduino.h>
#include "realtime_data.h"
#include "globals.h"
#include "crank.h"

// *********************************************
void serialUpdate();
void cyclesUpdate();
void indicatorsUpdate();
void millisUpdate();
void tpsUpdate();
void rpmUpdate();

Scheduler runner;
Task t1(10,     TASK_FOREVER, &serialUpdate,        &runner, true); // serial data rate limit to 100 read per seconds
Task t2(1000,   TASK_FOREVER, &cyclesUpdate,        &runner, true);
Task t3(1000,   TASK_FOREVER, &indicatorsUpdate,    &runner, true);
Task t4(100,    TASK_FOREVER, &millisUpdate,        &runner, true);
Task t5(2,      TASK_FOREVER, &tpsUpdate,           &runner, true); // heavy task
Task t6(0,      TASK_FOREVER, &rpmUpdate,           &runner, true);

volatile unsigned long times = 0;
// *********************************************
void rt_update() {
    times++;
    runner.execute();
}

void serialUpdate() {
    ts.update();
}

void cyclesUpdate() {
    rt_data.cyclesPerSecond = times;
    times = 0;
}

void indicatorsUpdate() {
    rt_data.running = rt_data.rpm != 0;
}

void millisUpdate() {
    rt_data.millisecond = millis();
}

void tpsUpdate() {
    rt_data.tps = map(analogRead(PIN_TPS), p1.tpsMin, p1.tpsMax, 0, 100);
}

void rpmUpdate() {
    rt_data.rpm = updateCrank();
}