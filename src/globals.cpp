#include "globals.h"
#include <Arduino.h>
#include <TS_lib.h>

char CODE_VERSION[] = "CarIgnition_10-2025";

Stream* serial= &Serial;
page1 p1;
realtime_data rt_data;

Page page_1 = {&p1, sizeof(p1)};
Page pages[] = {page_1};
Rt_values rt_values = {&rt_data, sizeof(rt_data)};

TS_lib ts = TS_lib(serial, &rt_values, pages, 1);