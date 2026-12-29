#pragma once

#include "Types.hpp"

namespace al { class HitSensor; }

namespace rp { bool isPlayerHipDrop(al::HitSensor* playerSensor); } // 002732F4
namespace al { bool isMsgPlayerFloorTouch(u32 msg); } // 00273310
