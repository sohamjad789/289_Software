#pragma once
#include <stdint.h>
namespace jarvis {
struct Config {
  // Software defaults, NOT hardware calibration.
  uint32_t freshnessMs=250, phaseTimeoutMs=15000;
  float stopCm=0; // Must be calibrated before mission start.
  unsigned eggTarget=1;
  // Index = leftBlack*2 + rightBlack. Stop on ambiguous patterns by default.
  enum Steering { Stop, Forward, Left, Right } line[4]={Stop,Stop,Stop,Stop};
};
constexpr int leftIrPin=34;
constexpr int rightIrPin=-1; // GPIO35 proposed, not confirmed.
constexpr int blackThreshold=2000;
}

