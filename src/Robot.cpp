#include "Robot.h"
#include <math.h>
namespace jarvis {
bool Robot::start(uint32_t now,Readiness r) {
 if(state_!=State::Idle || !r.all() || !isfinite(c_.stopCm) || c_.stopCm<=0 ||
    c_.eggTarget<1 || c_.eggTarget>3 || !c_.freshnessMs || !c_.phaseTimeoutMs) return false;
 bool forward=false;for(auto x:c_.line) forward=forward||x==Config::Forward;
 if(!forward)return false;
 enter(State::Outbound,now);return true;
}
Output Robot::fail(const char* why,uint32_t now){fault_=why;enter(State::Fault,now);Output o;o.arm=ArmRequest::Cancel;return o;}
Output Robot::tick(uint32_t now,const Sample& s,bool armDone) {
 Output o;
 if(s.emergencyStop)return fail("emergency stop",now);
 if(state_==State::Idle||state_==State::Complete||state_==State::Fault)return o;
 if(uint32_t(now-entered_)>=c_.phaseTimeoutMs)return fail("phase timeout",now);
 const bool line=s.lineValid&&fresh(now,s.lineAt);
 const bool range=s.rangeValid&&fresh(now,s.rangeAt)&&isfinite(s.cm)&&s.cm>0;
 switch(state_) {
 case State::Outbound:
   if(s.markerValid&&fresh(now,s.markerAt)&&s.zone>=0&&s.zone<3&&!completed_[s.zone]) {
     zone_=s.zone;enter(State::Approach,now);break;
   }
   if(line)o.drive=follow(c_,s.leftBlack,s.rightBlack,false);
   break;
 case State::Approach:
   // Stop on absent/stale/invalid distance. Never interpret a timeout as zero.
   if(!range)break;
   if(s.cm<=c_.stopCm){enter(State::Pickup,now);o.arm=ArmRequest::Pickup;break;}
   if(line)o.drive=follow(c_,s.leftBlack,s.rightBlack,true);
   break;
 case State::Pickup: if(armDone)enter(State::VerifyCapture,now);break;
 case State::VerifyCapture:
   if(s.captureConfirmed)enter(State::TurnHome,now);break;
 case State::TurnHome: case State::TurnOut:
   if(s.turnDone)enter(state_==State::TurnHome?State::ReacquireHome:State::ReacquireOut,now);
   else o.drive.motion=Motion::Turn;
   break;
 case State::ReacquireHome: case State::ReacquireOut:
   if(line && c_.line[(s.leftBlack?2:0)+(s.rightBlack?1:0)]==Config::Forward)
     enter(state_==State::ReacquireHome?State::Return:State::Outbound,now);
   // No blind search: keep stopped until adapter/operator presents centered line.
   break;
 case State::Return:
   // Pickup markers intentionally ignored on the return trip.
   if(s.baseValid&&fresh(now,s.baseAt)&&s.base){enter(State::Release,now);o.arm=ArmRequest::Release;break;}
   if(line)o.drive=follow(c_,s.leftBlack,s.rightBlack,false);
   break;
 case State::Release: if(armDone)enter(State::VerifyRelease,now);break;
 case State::VerifyRelease:
   if(s.releaseConfirmed){completed_[zone_]=true;++delivered_;zone_=-1;
     enter(delivered_>=c_.eggTarget?State::Complete:State::TurnOut,now);}
   break;
 default:break;
 } return o;
}
}

