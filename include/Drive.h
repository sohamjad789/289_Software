#pragma once
#include "Config.h"
namespace jarvis {
enum class Motion { Stop, Forward, Left, Right, Turn };
struct DriveCommand { Motion motion=Motion::Stop; bool slow=false; };
// Hardware implementation intentionally cannot energize unknown motor drivers.
class Drive { public: void begin() {} void apply(DriveCommand); bool ready() const {return false;} };
DriveCommand follow(const Config&, bool left, bool right, bool slow);
}

