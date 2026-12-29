#pragma once

#include "Library/LiveActor/ActorLightType.hpp"
#include "Types.hpp"

struct S_00216E90;

// 0x4 bytes, as far as is known
struct S_00216E90
{
    s32 unk0; // 0
};

namespace al { void sendActorLightByType(const ActorLightType& lightType); } // 00216E90
