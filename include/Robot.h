#pragma once
#include "Config.h"
#include "Sensors.h"
#include "Drive.h"
namespace jarvis {
enum class State { Idle, Outbound, Approach, Pickup, VerifyCapture,
 TurnHome, ReacquireHome, Return, Release, VerifyRelease,
 TurnOut, ReacquireOut, Complete, Fault };
enum class ArmRequest { None, Pickup, Release, Cancel };
struct Output { DriveCommand drive; ArmRequest arm=ArmRequest::None; };
struct Readiness {
 bool drive=false,line=false,range=false,markers=false,base=false,turn=false,arm=false;
 bool all() const {return drive&&line&&range&&markers&&base&&turn&&arm;}
};
class Robot {
public:
 explicit Robot(const Config& c):c_(c) {}
 bool start(uint32_t now, Readiness);
 Output tick(uint32_t now,const Sample&,bool armDone=false);
 State state() const{return state_;}
 bool completed(unsigned z) const{return z<3 && completed_[z];}
 unsigned delivered() const{return delivered_;}
 const char* fault() const{return fault_;}
private:
 Config c_; State state_=State::Idle; uint32_t entered_=0;
 bool completed_[3]={false,false,false}; unsigned delivered_=0; int zone_=-1;
 const char* fault_="";
 bool fresh(uint32_t now,uint32_t at) const{return uint32_t(now-at)<=c_.freshnessMs;}
 void enter(State s,uint32_t now){state_=s;entered_=now;}
 Output fail(const char* reason,uint32_t now);
};
}

