#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001CF730_0;
namespace al { class JointControllerCallback; }
namespace nw { namespace gfx { class Skeleton; } }
namespace nw { namespace os { class IAllocator; } }

// 0x20 bytes, as far as is known
struct S_001CF730_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    u8 unk18[0x4];
    s32 unk1C; // 1C
};

// The model calls it for each joint while it works out the pose, and it lets one controller change the joint.
// 0x10 bytes
class al::JointControllerCallback
{
public:
    JointControllerCallback(nw::os::IAllocator* allocator, nw::gfx::Skeleton* skeleton); // 002417C0
    virtual sead::Matrix34f* calcJoint(nw::gfx::Skeleton* skeleton, s32 jointIndex); // 001CF730 v00
    virtual void vf04(); // 001CF7E4 v04

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::Skeleton* mSkeleton; // 8
    void* mController; // C
};
