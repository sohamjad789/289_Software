#pragma once
#include <stddef.h>
#include <stdint.h>
namespace jarvis {
struct ArmStep { int armDegrees; int scoopDegrees; uint32_t dwellMs; };
class ArmOutput {
public: virtual ~ArmOutput() {};
  virtual bool ready() const=0;
  virtual void move(int armDegrees,int scoopDegrees)=0;
  virtual void stop()=0;
};
// Caller owns immutable steps until completion/cancel. No invented angles.
class Arm {
public:
  explicit Arm(ArmOutput& out):out_(out) {}
  bool start(const ArmStep*,size_t,uint32_t);
  void tick(uint32_t); void cancel();
  bool done() const {return done_;}
private:
  ArmOutput& out_; const ArmStep* steps_=nullptr;
  size_t count_=0,index_=0; uint32_t since_=0; bool done_=false;
};
}

