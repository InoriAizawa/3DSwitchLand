#pragma once

#include "Library/Nw/AnimFrameController.hpp"
#include "Library/Nw/C_003D91E8.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_002A3740_10;
struct S_002A3740_44;
struct S_002A3740_54;
struct S_C_003D830C_0;
struct S_C_003D830C_14;
struct S_C_003D830C_54;
namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class BaseAnimEvaluator; } }
namespace nw { namespace math { class Transform3; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x30 bytes, as far as is known
struct S_C_003D830C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    u8 unk24[0x8];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_C_003D830C_14
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_C_003D830C_54
{
    u8 unk0[0x18];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_002A3740_44
{
    sead::Matrix34f* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002A3740_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002A3740_54
{
    nw::math::Transform3* unk0; // 0
};

// Plays one animation. The animation index is that of a member of the group in the animation, the member index the other way around; both are -1 where there is none.
// 0x58 bytes, as far as is known
class nw::gfx::BaseAnimEvaluator
{
public:
    virtual ~BaseAnimEvaluator(); // 002A3B10 v00
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033A664 v08
    virtual s32 tryBind(nw::gfx::AnimGroup* animGroup); // 002A3740 v0C
    virtual void release(); // 002A3734 v10
    virtual void updateFrame(); // 002A36E0 v14
    virtual void* getResult(void* out, s32 memberIndex) = 0; // v18
    virtual bool hasMemberAnim(s32 memberIndex) = 0; // v1C
    virtual void updateCache() = 0; // v20

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::AnimGroup* mAnimGroup; // 8
    s32 mAnimType; // C
    nw::os::IAllocator* mAnimIndexAllocator; // 10
    s32* mAnimIndicesBegin; // 14
    s32* mAnimIndicesEnd; // 18
    u32 mAnimIndexCapacity; // 1C
    nw::os::IAllocator* mMemberIndexAllocator; // 20
    s32* mMemberIndicesBegin; // 24
    s32* mMemberIndicesEnd; // 28
    u32 mMemberIndexCapacity; // 2C
    C_003D91E8 unk30; // 30
    nw::gfx::AnimFrameController mAnimFrameController; // 34
    nw::anim::ResAnim* mResAnim; // 54
};

inline nw::gfx::BaseAnimEvaluator::~BaseAnimEvaluator()
{
    mMemberIndicesEnd = mMemberIndicesBegin;
    nw::os::IAllocator* memberIndexAllocator = mMemberIndexAllocator;
    if (memberIndexAllocator) {
        s32* memberIndicesBegin = mMemberIndicesBegin;
        if (memberIndicesBegin) vcall<void>(memberIndexAllocator, 0xC, (s32)memberIndicesBegin);
    }
    mAnimIndicesEnd = mAnimIndicesBegin;
    nw::os::IAllocator* animIndexAllocator = mAnimIndexAllocator;
    if (animIndexAllocator) {
        s32* animIndicesBegin = mAnimIndicesBegin;
        if (animIndicesBegin) vcall<void>(animIndexAllocator, 0xC, (s32)animIndicesBegin);
    }
}
