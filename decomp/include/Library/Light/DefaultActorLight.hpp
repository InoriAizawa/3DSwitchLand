#pragma once

#include "Library/LiveActor/ActorLightType.hpp"
#include "Types.hpp"

struct S_001E9358;

// 0x4 bytes, as far as is known
struct S_001E9358
{
    s32 unk0; // 0
};

namespace al { void sendDefaultActorLight(const ActorLightType& lightType); } // 001E9358
