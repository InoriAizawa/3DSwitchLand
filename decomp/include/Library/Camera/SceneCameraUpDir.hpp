#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001C7E8C;
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_001C7E8C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { void getSceneCameraUpDir(sead::Vector3f* outDir); } // 001C7E8C
namespace al { f32 calcDistanceH(al::LiveActor* actor, const sead::Vector3f& position); } // 001C7EB4
