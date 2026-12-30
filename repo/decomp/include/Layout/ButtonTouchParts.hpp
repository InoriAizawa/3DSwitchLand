#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00195F2C_;
namespace sead { class ControllerMgr; }

// 0x8 bytes, as far as is known
struct S_00195F2C_
{
    f32 unk0; // 0
    f32 unk4; // 4
};

namespace rp { void convertTouchPosToLayoutPos(sead::Vector2f* outPos, const sead::Vector2f& touchPos); } // 00195F2C
namespace al { sead::Vector2f& getPadTouchPos(s32 port); } // 001D7A34

extern sead::ControllerMgr* sControllerMgr;
