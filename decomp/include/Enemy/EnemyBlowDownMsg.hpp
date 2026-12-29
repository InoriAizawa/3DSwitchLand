#pragma once

#include "Types.hpp"

class EnemyStateBlowDown;
namespace al { class HitSensor; }
namespace al { class Nerve; }

namespace rp { void startBlowDownByMsg(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* state); } // 0027B6FC
namespace al { bool isMsg9(u32 msg); } // 0027B750
namespace rp { bool tryReceiveMsgBlowDown(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* state, al::Nerve* nerve); } // 0027B760
