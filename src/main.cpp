#include <Arduino.h>
#include "Robot.h"
#include "Arm.h"
using namespace jarvis;
Sensors sensors; Drive drive;
#ifndef JARVIS_SIMULATION
void setup(){Serial.begin(115200);sensors.begin();drive.begin();Serial.println("IR diagnostic only; actuators disabled. GPIO34 active.");}
void loop(){static uint32_t last=0;auto now=millis();if(uint32_t(now-last)>=100){last=now;auto s=sensors.read(now);Serial.printf("left black=%d; second sensor configured=%d\n",s.leftBlack,rightIrPin>=0);}}
#else
// Serial event injection: entirely simulated, no sensor/actuator pin access.
Config simulationConfig(){Config c;c.stopCm=10;c.line[0]=Config::Forward;return c;}
Robot robot(simulationConfig());Sample input;bool done=false;
void setup(){Serial.begin(115200);Serial.println("SIM ONLY: s=start l=center z/x/c=zone0/1/2 n=near f=far u=invalid range a=arm done p=capture t=turn b=base r=release !=stop");}
void loop(){auto now=millis();input.turnDone=input.captureConfirmed=input.releaseConfirmed=false;done=false;
 if(Serial.available()){switch(Serial.read()){
 case 's':{Readiness r;r.drive=r.line=r.range=r.markers=r.base=r.turn=r.arm=true;robot.start(now,r);break;}
 case 'l':input.lineValid=true;input.lineAt=now;break;
 case 'z':input.zone=0;input.markerValid=true;input.markerAt=now;break;
 case 'x':input.zone=1;input.markerValid=true;input.markerAt=now;break;
 case 'c':input.zone=2;input.markerValid=true;input.markerAt=now;break;
 case 'n':input.cm=5;input.rangeValid=true;input.rangeAt=now;break;
 case 'f':input.cm=20;input.rangeValid=true;input.rangeAt=now;break;
 case 'u':input.rangeValid=false;break;
 case 'a':done=true;break;case 'p':input.captureConfirmed=true;break;
 case 't':input.turnDone=true;break;case 'b':input.base=true;input.baseValid=true;input.baseAt=now;break;
 case 'r':input.releaseConfirmed=true;break;case '!':input.emergencyStop=true;break;
 }}
 auto out=robot.tick(now,input,done);static int previous=-1;
 if(previous!=int(robot.state())){previous=int(robot.state());Serial.printf("state=%d arm request=%d delivered=%u fault=%s\n",previous,int(out.arm),robot.delivered(),robot.fault());}
}
#endif

