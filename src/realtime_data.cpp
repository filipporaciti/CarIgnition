#include <TaskScheduler.h>
#include <Arduino.h>
#include "realtime_data.h"
#include "globals.h"

// *********************************************
void serialUpdate();
void indicatorsUpdate();
void cyclesUpdate();


Scheduler runner;
Task t1(10,     TASK_FOREVER, &serialUpdate,        &runner, true); // serial data rate limit to 100 read per seconds
Task t2(1000,   TASK_FOREVER, &cyclesUpdate,        &runner, true);
Task t3(1000,   TASK_FOREVER, &indicatorsUpdate,    &runner, true);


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