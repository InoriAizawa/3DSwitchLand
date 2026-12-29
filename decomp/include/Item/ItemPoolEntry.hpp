#pragma once

#include "Types.hpp"

namespace al { class LiveActor; }

// What one actor may still take out of a pool; a free entry holds the next free one in its first word.
// 0x10 bytes, as far as is known
class ItemPoolEntry
{
public:
    al::LiveActor* mActor; // 0
    const char* mActorName; // 4
    s32 mRemainingNum; // 8
    u8 unkC[0x4];
};
