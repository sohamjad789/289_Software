#pragma once
#include <stdint.h>
namespace jarvis {
struct Sample {
  bool lineValid=false, leftBlack=false, rightBlack=false;
  uint32_t lineAt=0;
  bool rangeValid=false; float cm=0; uint32_t rangeAt=0;
  // -1 = no marker; 0..2 are semantic zone IDs, not assumed sensor colors.
  int zone=-1; bool markerValid=false; uint32_t markerAt=0;
  bool base=false, baseValid=false; uint32_t baseAt=0;
  bool turnDone=false; // Event from current turn's adapter, consumed once.
  bool captureConfirmed=false, releaseConfirmed=false;
  bool emergencyStop=false;
};
class Sensors { public: void begin(); Sample read(uint32_t now); };
}

