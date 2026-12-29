#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class AnimBinding; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace os { class IAllocator; } }

// The animation groups of a scene node and what plays on each: every group has room for the same number of animation objects.
// 0x2c bytes, as far as is known
class nw::gfx::AnimBinding
{
public:
    virtual ~AnimBinding(); // 00298758 v00
    void evaluate(s32 timing); // 00271DC4

    nw::os::IAllocator* mAllocator; // 4
    nw::os::IAllocator* mAnimGroupAllocator; // 8
    nw::gfx::AnimGroup** mAnimGroupsBegin; // C
    nw::gfx::AnimGroup** mAnimGroupsEnd; // 10
    u32 mAnimGroupCapacity; // 14
    nw::os::IAllocator* mAnimObjectAllocator; // 18
    void** mAnimObjectsBegin; // 1C
    void** mAnimObjectsEnd; // 20
    u32 mAnimObjectCapacity; // 24
    s32 mMaxAnimObjectNumPerGroup; // 28
};
