#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class BalloonMiiIconNrvAppear;
struct S_0025F834;
namespace al { class LayoutActor; }

// 0x8 bytes, as far as is known
struct S_0025F834
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace al { void startFreezeLayoutAnim(al::LayoutActor* actor, const sead::SafeString& animName, f32 frame); } // 0025F834

extern BalloonMiiIconNrvAppear sBalloonMiiIconNrvAppear;
