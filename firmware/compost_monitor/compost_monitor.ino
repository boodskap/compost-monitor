// Solar compost monitor: Seeed XIAO nRF52840 + Wio-SX1262 + one DS18B20 probe at the end of a pipe.
// Measures the core of the heap, and says when it is too hot or has cooled and wants turning.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "compost_logic.h"
#include "sensor_node.h"

constexpr uint8_t PIN_PROBE = D0;        // the probe's data wire, with 4.7 k to 3V3
constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C
constexpr int TRIES = 3;

OneWire bus(PIN_PROBE);
compost::Heap heap;
compost::WarmestOfDay warmest;

// One measurement. There is one probe on the wire, so it needs no address. Returns false if it
// did not answer properly.
bool readProbe(int16_t& tenths) {
  if (!bus.reset()) return false;
  // 11 bits: write the scratchpad (two spare bytes and the resolution)
  bus.skip();
  bus.write(0x4E);
  bus.write(0);
  bus.write(0);
  bus.write(0x5F);
  bus.reset();
  bus.skip();
  bus.write(0x44);  // measure
  delay(CONVERSION_MS);

  uint8_t data[9];
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) return false;  // all zeros: a short circuit
  const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  if (raw == 0x0550) return false;  // 85 °C: it lost power and has not measured
  tenths = compost::tenths(raw);
  return true;
}

void prepareSensor() {}

void measure(sensorlink::Report& report, float) {
  int16_t t = 0;
  bool good = false;
  for (int i = 0; i < TRIES && !good; i++) good = readProbe(t);
  if (good) {
    compost::Limits limits;
    limits.high = setting(sensorlink::kHighC) * 10;
    limits.low = setting(sensorlink::kLowC) * 10;
    limits.delayMs = setting(sensorlink::kAlarmDelayMin) * 60000UL;
    const uint32_t now = millis();
    heap.read(t, now, limits);
    warmest.read(t, now);
    report.values.add(sensorlink::kTemperature, t);
    report.values.add(sensorlink::kAlarm, heap.alarm());
  }
  report.values.add(sensorlink::kSensorFault, !good);
  if (good) report.values.add(sensorlink::kWarmest, warmest.value());
}

void setup() { beginNode(); }
void loop() { runNode(); }
