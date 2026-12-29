#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0027CC74;
namespace al { class LiveActor; }

// 0x34 bytes, as far as is known
struct S_0027CC74
{
    sead::Vector3f unk0; // 0
    sead::Vector3f unkC; // C
    u8 unk18[0x4];
    sead::Vector3f unk1C; // 1C
    sead::Vector3f unk28; // 28
};

void crossProduct(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); // 0027CCFC
namespace al { void syncRailTrans(al::LiveActor* actor); } // 0027CD24
namespace al { bool moveRailTurn(al::LiveActor* actor, f32 speed, f32 edgeMargin); } // 0027CD34
namespace al { bool isActionEnd(al::LiveActor* actor); } // 0027CE58
