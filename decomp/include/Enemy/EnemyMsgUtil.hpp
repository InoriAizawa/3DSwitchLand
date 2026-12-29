#pragma once

#include "Types.hpp"

namespace al { class HitSensor; }

namespace rp { bool tryReceiveMsgPressDown(u32 msg, al::HitSensor* other, al::HitSensor* self); } // 0014AC28
namespace rp { bool trySendMsgPush(al::HitSensor* sender, al::HitSensor* receiver); } // 0014AC6C
