#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00273EA4;
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_00273EA4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

namespace al { bool isMsg35(u32 msg); } // 00273E10
namespace al { bool moveSyncRailTurn(al::LiveActor* actor, f32 speed); } // 00273E20
namespace al { bool turnToTarget(al::LiveActor* actor, const sead::Vector3f& target, f32 degree); } // 00273E54
namespace al { void calcTransLocalOffset(sead::Vector3f* offset, al::LiveActor* actor, const sead::Vector3f& trans); } // 00273EA4
