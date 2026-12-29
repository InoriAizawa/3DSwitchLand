#pragma once


namespace al { class HitSensor; }
namespace al { class Triangle; }

namespace rp { bool isPlayerEnableWearBox(al::HitSensor* playerSensor); } // 002CE980
namespace al { bool isDamageFireFloor(const al::Triangle& triangle); } // 002CE9A0
