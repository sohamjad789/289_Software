#include "Robot.h"
#include "Arm.h"
#include <cassert>
#include <cmath>
#include <iostream>
using namespace jarvis;
Readiness ready(){Readiness r;r.drive=r.line=r.range=r.markers=r.base=r.turn=r.arm=true;return r;}
Config config(unsigned target=1){Config c;c.stopCm=10;c.line[0]=Config::Forward;c.line[1]=Config::Right;c.line[2]=Config::Left;c.eggTarget=target;return c;}
Sample centered(uint32_t now){Sample s;s.lineValid=true;s.lineAt=now;return s;}
void deliver(Robot& r,int zone,uint32_t& t){
 auto s=centered(++t);s.markerValid=true;s.markerAt=t;s.zone=zone;r.tick(t,s);assert(r.state()==State::Approach);
 s.rangeValid=true;s.rangeAt=++t;s.cm=9;auto o=r.tick(t,s);assert(o.arm==ArmRequest::Pickup);assert(o.drive.motion==Motion::Stop);
 r.tick(++t,s,true);assert(r.state()==State::VerifyCapture);
 r.tick(++t,s);assert(r.state()==State::VerifyCapture);assert(!r.completed(zone));
 s.captureConfirmed=true;r.tick(++t,s);assert(r.state()==State::TurnHome);s.captureConfirmed=false;
 assert(r.tick(++t,s).drive.motion==Motion::Turn);
 s.turnDone=true;r.tick(++t,s);s.turnDone=false;assert(r.state()==State::ReacquireHome);
 s=centered(++t);r.tick(t,s);assert(r.state()==State::Return);
 s.markerValid=true;s.markerAt=++t;s.zone=(zone+1)%3;r.tick(t,s);assert(r.state()==State::Return);
 s.baseValid=true;s.base=true;s.baseAt=++t;o=r.tick(t,s);assert(o.arm==ArmRequest::Release);
 r.tick(++t,s,true);assert(r.state()==State::VerifyRelease);assert(!r.completed(zone));
 s.releaseConfirmed=true;r.tick(++t,s);assert(r.completed(zone));
}
struct FakeArm:ArmOutput {int moves=0,stops=0;bool enabled=true;bool ready()const override{return enabled;}void move(int,int)override{++moves;}void stop()override{++stops;}};
int main(){
 {Robot r(config());assert(!r.start(0,Readiness{}));assert(r.start(0,ready()));assert(!r.start(0,ready()));uint32_t t=0;deliver(r,0,t);assert(r.state()==State::Complete);assert(r.delivered()==1);assert(r.tick(++t,Sample{}).drive.motion==Motion::Stop);}
 {Robot r(config(3));r.start(0,ready());uint32_t t=0;for(int z=0;z<3;++z){deliver(r,z,t);if(z<2){assert(r.state()==State::TurnOut);Sample s;s.turnDone=true;r.tick(++t,s);s=centered(++t);r.tick(t,s);assert(r.state()==State::Outbound);s.markerValid=true;s.markerAt=++t;s.zone=z;r.tick(t,s);assert(r.state()==State::Outbound);}}assert(r.delivered()==3);assert(r.state()==State::Complete);}
 {Robot r(config());r.start(0,ready());auto s=centered(1);s.zone=0;s.markerValid=true;s.markerAt=1;r.tick(1,s);
 for(float cm:{0.f,-1.f,NAN,INFINITY}){s.rangeValid=true;s.rangeAt=2;s.cm=cm;assert(r.tick(2,s).drive.motion==Motion::Stop);assert(r.state()==State::Approach);}
 s.cm=1;s.rangeAt=0;assert(r.tick(300,s).drive.motion==Motion::Stop);assert(r.state()==State::Approach);
 s.rangeAt=301;s.rangeValid=false;r.tick(301,s);assert(r.state()==State::Approach);
 r.tick(15001,s);assert(r.state()==State::Fault);}
 {Robot r(config());r.start(0,ready());auto s=centered(0);assert(r.tick(251,s).drive.motion==Motion::Stop);s.emergencyStop=true;assert(r.tick(252,s).arm==ArmRequest::Cancel);assert(r.state()==State::Fault);}
 {Robot r(config());r.start(0,ready());auto s=centered(300);s.markerValid=true;s.markerAt=0;s.zone=0;r.tick(300,s);assert(r.state()==State::Outbound);s.markerAt=300;s.zone=3;r.tick(300,s);assert(r.state()==State::Outbound);}
 {Config c=config();c.stopCm=0;Robot r(c);assert(!r.start(0,ready()));Config empty;empty.stopCm=10;Robot q(empty);assert(!q.start(0,ready()));}
 {Robot r(config());uint32_t start=0xfffffff0;r.start(start,ready());auto s=centered(start);assert(r.tick(10,s).drive.motion==Motion::Forward);}
 {FakeArm out;Arm arm(out);ArmStep steps[]={{10,20,100},{30,40,200}};assert(arm.start(steps,2,0));assert(!arm.start(steps,2,0));arm.tick(99);assert(out.moves==1);arm.tick(100);assert(out.moves==2);assert(!arm.done());arm.tick(300);assert(arm.done());arm.cancel();assert(!arm.done());assert(out.stops==1);ArmStep bad[]={ {-1,0,100} };assert(!arm.start(bad,1,0));out.enabled=false;assert(!arm.start(steps,2,0));}
 std::cout<<"All mission and arm assertions passed.\n";
}

