#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class ResBone; } }

// Flags: 4 no translate blended yet, 8 no scale yet, 0x10 no rotation yet, 0x20 identity, 0x40 identity apart from the scale, 0x80 no rotation, 0x100 no translate, 0x200 scale is one, 0x400 scale is uniform, 0x800 changed, 0x40000000 the rotation is held as a quaternion (its x, y, z in the first row and w in the second row).
// 0x40 bytes, as far as is known
class nw::gfx::CalculatedTransform
{
public:
    CalculatedTransform(); // 002A5950
    void updateRotateIdentityFlag(); // 002A55CC
    void updateRotateIdentityFlagByDiagonal(); // 0022F2C0
    void updateTranslateZeroFlag(); // 0022F270
    void updateIdentityFlags(); // 0022F23C
    nw::gfx::CalculatedTransform* getIdentity(); // 002164F0
    void setIdentityFlags(u32 flags); // 002C99A4

    sead::Matrix34f mMtx; // 0
    sead::Vector3f mScale; // 30
    u32 mFlags; // 3C
};

// mFlags: 1 the transform is the identity, 2 no translation, 4 no rotation, 8 the scale is one, 16 the scale is the same on all axes, 32 the parent's scale is taken out (Maya).
// 0x44 bytes, as far as is known
class nw::gfx::ResBone
{
public:
    s32 mNameOffset; // 0
    u32 mFlags; // 4
    s32 mJointIndex; // 8
    s32 mParentJointIndex; // C
    u8 unk10[0x10];
    sead::Vector3f mScale; // 20
    sead::Vector3f mRotate; // 2C
    sead::Vector3f mTranslate; // 38
};

namespace nw { namespace gfx { void setTransformFromBone(nw::gfx::CalculatedTransform* transform, nw::gfx::ResBone* bone); } } // 002A5674
