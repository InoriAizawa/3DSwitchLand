#pragma once

#include "Library/Nw/BaseAnimEvaluator.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace gfx { class AnimEvaluator; } }
namespace nw { namespace gfx { class AnimResult; } }
namespace nw { namespace gfx { class AnimSharedCache; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// Plays one animation of any kind. It can keep the results of all members in a buffer, so that they are only worked out again after the frame has changed.
// 0x74 bytes, as far as is known
class nw::gfx::AnimEvaluator : public nw::gfx::BaseAnimEvaluator
{
public:
    AnimEvaluator(nw::os::IAllocator* allocator); // 00261CA8
    ~AnimEvaluator(); // 0029C0EC
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338A68 v08
    virtual void* getResult(void* out, s32 memberIndex); // 00338A74 v18
    virtual bool hasMemberAnim(s32 memberIndex); // 00338A48 v1C
    virtual void updateCache(); // 0029BE94 v20
    virtual s32 changeAnim(nw::anim::ResAnim* resAnim); // 0029BC80 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 calcCacheSize(); // 0029C05C v2C
    void updateCacheIfDirty(); // 0029BE98
    void initCaches(); // 0029BFD0
    void restoreOriginalValue(s32 memberIndex); // 002A3668
    s32 initialize(nw::anim::ResAnim** resAnim, s32 maxMemberNum, s32 maxAnimMemberNum, bool isAllocCache); // 00261864

    bool mIsCacheDirty; // 58
    bool mIsCacheSizeFixed; // 59
    bool mIsUseSharedCache; // 5A
    u8 unk5B[0x1];
    nw::gfx::AnimResult* mCacheBuffer; // 5C
    nw::gfx::AnimSharedCache* mSharedCache; // 60
    nw::os::IAllocator* mCacheAllocator; // 64
    nw::gfx::AnimResult** mCachesBegin; // 68
    nw::gfx::AnimResult** mCachesEnd; // 6C
    u32 mCacheCapacity; // 70
};
