// Stands in for the shared sensor_node.h: settings, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);

extern int32_t fakeHighC;  // 0: the first value
inline int32_t setting(uint8_t code) {
  if (fakeHighC && code == sensorlink::kHighC) return fakeHighC;
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
