#include "Sensors.h"
#include "Config.h"
#include <Arduino.h>
namespace jarvis {
void Sensors::begin(){pinMode(leftIrPin,INPUT);if(rightIrPin>=0)pinMode(rightIrPin,INPUT);}
Sample Sensors::read(uint32_t now){
 Sample s;s.leftBlack=analogRead(leftIrPin)>blackThreshold;s.lineAt=now;
 if(rightIrPin>=0){s.rightBlack=analogRead(rightIrPin)>blackThreshold;s.lineValid=true;}
 // Range/color/base remain invalid until verified adapters are installed.
 return s;
}

} // namespace jarvis

