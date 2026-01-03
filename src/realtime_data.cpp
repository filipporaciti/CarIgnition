#include <TaskScheduler.h>
#include <Arduino.h>
#include "realtime_data.h"
#include "globals.h"

// *********************************************
void serialUpdate();
void cyclesUpdate();
void indicatorsUpdate();
void millisUpdate();


Scheduler runner;
Task t1(10,     TASK_FOREVER, &serialUpdate,        &runner, true); // serial data rate limit to 100 read per seconds
Task t2(1000,   TASK_FOREVER, &cyclesUpdate,        &runner, true);
Task t3(1000,   TASK_FOREVER, &indicatorsUpdate,    &runner, true);
Task t4(100, 	TASK_FOREVER, &millisUpdate, 		&runner, true);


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