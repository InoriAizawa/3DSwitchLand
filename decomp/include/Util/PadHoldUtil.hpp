#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { sead::Vector2f& getPadLeftStick(s32 port); } // 0026DB44
namespace rp { bool isPadHoldDash(s32 port); } // 0026DB90
namespace rp { bool isPadTriggerXY(s32 port); } // 0026DBBC
namespace rp { bool isPadHoldSquat(s32 port); } // 0026DBE8
namespace rp { bool isPadHoldJump(s32 port); } // 0026DC14
