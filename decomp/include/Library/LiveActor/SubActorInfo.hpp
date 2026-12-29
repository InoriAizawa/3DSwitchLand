#pragma once

#include "Types.hpp"

namespace al { class LiveActor; }
namespace al { class SubActorInfo; }

// 0xc bytes, as far as is known
class al::SubActorInfo
{
public:
    al::LiveActor* mActor; // 0
    u8 unk4[0x4];
    u32 mSyncFlags; // 8
};
