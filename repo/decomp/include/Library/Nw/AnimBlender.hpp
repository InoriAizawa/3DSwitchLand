#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D8008_10;
struct S_C_003D8008_10_0;
struct S_C_003D8008_14;
struct S_C_003D8008_14_0;
struct S_C_003D8008_14_0_0;
namespace nw { namespace gfx { class AnimBlender; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x4 bytes, as far as is known
struct S_C_003D8008_14
{
    S_C_003D8008_14_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_C_003D8008_14_0_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x10 bytes, as far as is known
struct S_C_003D8008_10_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_003D8008_14_0
{
    S_C_003D8008_14_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D8008_10
{
    S_C_003D8008_10_0* unk0; // 0
};

// Mixes the results of several animation objects.
// 0x20 bytes, as far as is known
class nw::gfx::AnimBlender
{
public:
    virtual ~AnimBlender(); // 0029887C v00
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 003388E8 v08
    virtual s32 tryBind(nw::gfx::AnimGroup* animGroup); // 00298870 v0C
    virtual void release() {} // never called: not in the game, v10
    virtual void updateFrame(); // 0029881C v14
    virtual void* getResult(void* out, s32 memberIndex) = 0; // v18
    virtual bool hasMemberAnim(s32 memberIndex); // 00338878 v1C
    virtual void updateCache(); // 002987C8 v20

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::AnimGroup* mAnimGroup; // 8
    u8 unkC[0x4];
    nw::os::IAllocator* mAnimObjectAllocator; // 10
    void** mAnimObjectsBegin; // 14
    void** mAnimObjectsEnd; // 18
    u32 mAnimObjectCapacity; // 1C
};

inline nw::gfx::AnimBlender::~AnimBlender()
{
    mAnimObjectsEnd = mAnimObjectsBegin;
    nw::os::IAllocator* animObjectAllocator = mAnimObjectAllocator;
    if (animObjectAllocator) {
        void** animObjectsBegin = mAnimObjectsBegin;
        if (animObjectsBegin) vcall<void>(animObjectAllocator, 0xC, (s32)animObjectsBegin);
    }
}

extern nw::ut::internal::RuntimeTypeInfo sAnimBlenderTypeInfo;
