#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class SceneNodeDescription; } }

// What a node is made with: whether its arrays can grow and for how many entries there is room.
// 0x10 bytes, as far as is known
class nw::gfx::SceneNodeDescription
{
public:
    bool mIsFixedSizeMemory; // 0
    bool mIsAnimationEnabled; // 1
    u8 unk2[0x2];
    s32 mMaxCallbackNum; // 4
    s32 mMaxChildNum; // 8
    s32 mMaxAnimObjectNumPerGroup; // C
};
