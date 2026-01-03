#include <TaskScheduler.h>
#include <Arduino.h>
#include "realtime_data.h"
#include "globals.h"

// *********************************************
void serialUpdate();

Scheduler runner;
Task t1(10, TASK_FOREVER, &serialUpdate,    &runner, true); // serial data rate limit to 100 read per seconds


// *********************************************
void rt_update() {
	runner.execute();
}

void serialUpdate() {
	ts.update();
}

