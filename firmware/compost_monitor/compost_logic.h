// What the compost monitor decides: when the heap is too hot, and when it has cooled and wants
// turning. It uses no Arduino code, so it can also be tested on a computer. Times are millis(), and
// only differences are used, so it does not matter that they start again after 49 days.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace compost {

constexpr uint32_t kHour = 3600000;
constexpr int16_t kBackBy = 20;                    // tenths: this far back inside before a warning ends
constexpr int16_t kWorkingAbove = 50;              // tenths above the low limit: the heap has got going
constexpr uint32_t kWorkingAfter = 6 * kHour;      // for this long, so that a sunny hour does not count
constexpr uint32_t kRemindFor = 72 * kHour;        // a heap that stays cool is left in peace after this

struct Limits {
  int16_t high, low;  // tenths of a degree
  uint32_t delayMs;
};

// A condition that has to last before it counts.
class Lasting {
 public:
  // Returns true once it has been so at every reading for this long.
  bool check(bool now_so, uint32_t now, uint32_t forMs) {
    if (!now_so) {
      so_ = reached_ = false;
      return false;
    }
    if (!so_) {
      so_ = true;
      since_ = now;
    }
    // Remembered, because the time itself comes round again after 49 days.
    if (now - since_ >= forMs) reached_ = true;
    return reached_;
  }

 private:
  bool so_ = false, reached_ = false;
  uint32_t since_ = 0;
};

class Heap {
 public:
  // A new reading of the core, in tenths of a degree.
  void read(int16_t t, uint32_t now, const Limits& limits) {
    // Once it has warned, it has to come a little way back.
    tooHot_ = hotFor_.check(t > (tooHot_ ? limits.high - kBackBy : limits.high), now, limits.delayMs);

    if (warmFor_.check(t >= limits.low + kWorkingAbove, now, kWorkingAfter)) working_ = true;
    const bool cool = t < (cooled_ ? limits.low + kBackBy : limits.low);
    if (coolFor_.check(working_ && cool, now, limits.delayMs)) {
      if (!cooled_) cooledAt_ = now;
      cooled_ = true;
      if (now - cooledAt_ >= kRemindFor) working_ = cooled_ = false;  // until it has heated up again
    } else {
      cooled_ = false;
    }
  }

  bool tooHot() const { return tooHot_; }
  bool cooled() const { return cooled_; }   // it was working, and has cooled: turn it
  bool working() const { return working_; }
  bool alarm() const { return tooHot_ || cooled_; }

 private:
  Lasting hotFor_, warmFor_, coolFor_;
  bool tooHot_ = false, working_ = false, cooled_ = false;
  uint32_t cooledAt_ = 0;
};

// The highest reading of the last 24 hours, kept hour by hour.
class WarmestOfDay {
 public:
  void read(int16_t t, uint32_t now) {
    if (!started_) {
      started_ = true;
      hourAt_ = now;
      for (int16_t& h : hours_) h = kNone;
    }
    for (size_t moved = 0; now - hourAt_ >= kHour; hourAt_ += kHour) {
      if (moved++ >= kHours) {  // a long silence: nothing of it is left
        hourAt_ = now;
        break;
      }
      at_ = (at_ + 1) % kHours;
      hours_[at_] = kNone;
    }
    if (t > hours_[at_]) hours_[at_] = t;
  }
  int16_t value() const {
    int16_t highest = kNone;
    for (const int16_t h : hours_) if (h > highest) highest = h;
    return highest;
  }

 private:
  static constexpr size_t kHours = 24;
  static constexpr int16_t kNone = INT16_MIN;
  int16_t hours_[kHours] = {};
  size_t at_ = 0;
  uint32_t hourAt_ = 0;
  bool started_ = false;
};

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

}  // namespace compost
