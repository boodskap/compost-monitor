// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "../firmware/compost_monitor/compost_logic.h"

using namespace compost;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static const Limits limits = {650, 400, 2 * kHour};
static const uint32_t kStep = kHour / 2;

// Keeps the heap at t for some hours, with a reading every step.
static void stay(Heap& h, uint32_t& now, int16_t t, uint32_t hours, uint32_t step = kStep) {
  for (uint32_t done = 0; done < hours * kHour; done += step) {
    now += step;
    h.read(t, now, limits);
  }
}

int main() {
  CHECK(tenths(0x0191) == 251 && tenths(0) == 0 && tenths(-8) == -5 && tenths(0x07D0) == 1250);

  // Start just before millis() wraps, so that everything below also crosses that
  uint32_t now = UINT32_MAX - 20 * kHour;
  Heap h;
  // A new heap is cool: nothing to say
  stay(h, now, 280, 48);
  CHECK(!h.alarm() && !h.working());
  // A short warm spell is not a working heap
  stay(h, now, 460, 3);
  stay(h, now, 300, 24);
  CHECK(!h.alarm() && !h.working());
  // It gets going
  stay(h, now, 580, 10);
  CHECK(h.working() && !h.alarm());
  // Too hot, but only after the delay, and it ends with a little margin
  stay(h, now, 680, 2);
  CHECK(!h.tooHot());
  stay(h, now, 680, 1);
  CHECK(h.tooHot() && h.alarm());
  stay(h, now, 640, 1);
  CHECK(h.tooHot());
  stay(h, now, 620, 1);
  CHECK(!h.alarm());
  // A dip, as when it is turned, is no warning if it warms up again in time
  stay(h, now, 350, 1);
  stay(h, now, 550, 5);
  CHECK(!h.alarm());
  // It cools: turn it
  stay(h, now, 390, 3);
  CHECK(h.cooled() && h.alarm() && !h.tooHot());
  stay(h, now, 410, 2);
  CHECK(h.cooled());
  stay(h, now, 430, 1);
  CHECK(!h.alarm() && h.working());
  // It cools for good: the reminder ends by itself, and does not come back
  stay(h, now, 320, 70);
  CHECK(h.cooled());
  stay(h, now, 320, 10);
  CHECK(!h.alarm() && !h.working());
  stay(h, now, 300, 200);
  CHECK(!h.alarm());
  // Hot for more than 49 days: the warning must not lapse when the clock comes round
  stay(h, now, 700, 24 * 60);
  CHECK(h.tooHot());

  // The longest period, 12 hours, still warns
  Heap slow;
  stay(slow, now, 550, 24, 12 * kHour);
  CHECK(slow.working());
  stay(slow, now, 350, 24, 12 * kHour);
  CHECK(slow.cooled());

  // Turned off by limits that no heap reaches
  Heap off;
  const Limits never = {1250, -400, 2 * kHour};
  for (int i = 0; i < 100; i++) off.read(i < 50 ? 750 : 200, now += kStep, never);
  CHECK(!off.alarm());

  WarmestOfDay w;
  now = UINT32_MAX - 5 * kHour;
  w.read(600, now);
  for (int i = 0; i < 46; i++) w.read(500, now += kStep);
  CHECK(w.value() == 600);
  for (int i = 0; i < 4; i++) w.read(500, now += kStep);
  CHECK(w.value() == 500);
  w.read(-20, now += 100 * kHour);  // after a long silence only the new one counts
  CHECK(w.value() == -20);

  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
