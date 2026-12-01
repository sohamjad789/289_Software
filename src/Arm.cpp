#include "Arm.h"
namespace jarvis {
bool Arm::start(const ArmStep* s,size_t n,uint32_t now) {
  if(steps_ || !out_.ready() || !s || !n) return false;
  for(size_t i=0;i<n;++i) if(s[i].armDegrees<0 || s[i].armDegrees>180 ||
    s[i].scoopDegrees<0 || s[i].scoopDegrees>180 || !s[i].dwellMs) return false;
  steps_=s;count_=n;index_=0;since_=now;done_=false;
  out_.move(s[0].armDegrees,s[0].scoopDegrees);return true;
}
void Arm::tick(uint32_t now) {
  if(!steps_) return;
  if(!out_.ready()){cancel();return;}
  if(uint32_t(now-since_)<steps_[index_].dwellMs) return;
  if(++index_==count_){steps_=nullptr;done_=true;return;}
  since_=now;out_.move(steps_[index_].armDegrees,steps_[index_].scoopDegrees);
}
void Arm::cancel(){steps_=nullptr;done_=false;out_.stop();}
}

