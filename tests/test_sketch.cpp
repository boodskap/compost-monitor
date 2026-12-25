// Runs the sketch itself against a pretend probe. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "compost_monitor.ino"

uint32_t fakeMs = 0;
int32_t fakeHighC = 0;
std::vector<FakeProbe> fakeProbes;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static void set(float celsius) { fakeProbes[0].raw = static_cast<int16_t>(celsius * 16); }
static sensorlink::Report hours(uint32_t n) {
  sensorlink::Report r;
  for (uint32_t i = 0; i < 2 * n; i++) {
    delay(1800000);
    r = sensorlink::Report();
    measure(r, 25);
  }
  return r;
}

int main() {
  fakeProbes.resize(1);
  set(31.5f);
  setup();
  sensorlink::Report r = hours(1);
  // The receiver takes the first value as the main one
  CHECK(r.values.count == 4 && r.values.list[0].code == sensorlink::kTemperature && r.values.list[0].value == 315);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 0 && r.values.get(sensorlink::kSensorFault, 9) == 0);
  CHECK(r.values.get(sensorlink::kWarmest, 0) == 315);

  set(58);
  r = hours(12);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 0);
  set(68);
  r = hours(3);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 1);
  fakeHighC = 72;  // a new limit from the receiver counts at once
  r = hours(1);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 0);
  set(36);
  r = hours(3);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 1 && r.values.get(sensorlink::kWarmest, 0) == 680);

  // A probe that fails says so, and never sends a made-up temperature
  fakeProbes[0].damaged = true;
  r = hours(1);
  CHECK(r.values.count == 1 && r.values.get(sensorlink::kSensorFault, 0) == 1);
  fakeProbes[0].damaged = false;
  fakeProbes[0].raw = 0x0550;
  r = hours(1);
  CHECK(r.values.count == 1 && r.values.get(sensorlink::kSensorFault, 0) == 1);
  fakeProbes.clear();
  r = hours(1);
  CHECK(r.values.count == 1 && r.values.get(sensorlink::kSensorFault, 0) == 1);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
