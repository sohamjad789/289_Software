#include "Drive.h"
namespace jarvis {
void Drive::apply(DriveCommand) { /* Add verified driver backend here. */ }
DriveCommand follow(const Config& c,bool l,bool r,bool slow) {
  DriveCommand d; d.slow=slow;
  switch(c.line[(l?2:0)+(r?1:0)]) {
  case Config::Forward:d.motion=Motion::Forward;break;
  case Config::Left:d.motion=Motion::Left;break;
  case Config::Right:d.motion=Motion::Right;break;
  default:break;
  } return d;
}
}

