#pragma once

#include "Types.hpp"

struct S_00253A54;
namespace al { class LiveActor; }

// 0x1c bytes, as far as is known
struct S_00253A54
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

namespace al { void setColliderOffsetY(al::LiveActor* actor, f32 offsetY); } // 002537D8
namespace al { bool reboundVelocityFromCollision(al::LiveActor* actor, f32 floorRate, f32 wallRate, f32 ceilingRate, f32 minSpeed); } // 002538AC
namespace al { void setVisAnimFrameRate(al::LiveActor* actor, f32 frameRate); } // 00253A34
namespace al { void setVisAnimFrame(al::LiveActor* actor, f32 frame); } // 00253A44
