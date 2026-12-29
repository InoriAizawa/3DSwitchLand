#pragma once

#include "Types.hpp"

namespace al { class HitSensor; }
namespace al { class LiveActor; }

namespace al { bool isMtpAnimEnd(al::LiveActor* actor); } // 001C2ED0
namespace al { bool isMtsAnimEnd(al::LiveActor* actor); } // 001C2EE0
namespace al { s32 isSensorRide(al::HitSensor* a1); } // 001C2EF0
namespace al { bool isVisAnimEnd(al::LiveActor* actor); } // 001C2F04
namespace al { f32 normalizeAbs(f32 value, f32 min, f32 max); } // 001C2F14
