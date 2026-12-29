#pragma once

#include "Types.hpp"

struct S_001E21CC_0;
struct S_C_003D7148_C;
namespace al { class JointFunctorCallback; }
namespace nw { namespace gfx { class Skeleton; } }
namespace nw { namespace os { class IAllocator; } }

// 0x10 bytes, as far as is known
struct S_001E21CC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_003D7148_C
{
    s32* unk0; // 0
};

// The model calls it for each joint while it works out the pose, and it passes the joint's transform on to a functor.
// 0x10 bytes
class al::JointFunctorCallback
{
public:
    JointFunctorCallback(nw::os::IAllocator* allocator, nw::gfx::Skeleton* skeleton); // 001E2224
    virtual void updateJoint(nw::gfx::Skeleton* skeleton, s32 jointIndex); // 001E21CC v00
    virtual void vf04(); // 001E2244 v04

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::Skeleton* mSkeleton; // 8
    S_C_003D7148_C* mFunctor; // C
};
