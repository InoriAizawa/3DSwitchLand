#pragma once

#include "Library/Nw/AnimPrimitiveType.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00261CA8_0;
struct S_0029C064_0;
struct S_003424C0_;
struct S_003424C0__;
namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace anim { class ResAnimPtr; } }
namespace nw { namespace anim { class ResMemberAnim; } }
namespace nw { namespace anim { class ResMemberAnimPtr; } }
namespace nw { namespace gfx { class AnimResult; } }
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace math { class Transform3; } }
namespace sead { class Color4f; }

// 0xc bytes, as far as is known
struct S_00261CA8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Reads an animation of the file.
// 0x4 bytes, as far as is known
class nw::anim::ResAnimPtr
{
public:
    s32 calcCacheBufferSize(); // 0029C064

    nw::anim::ResAnim* mAnim; // 0
};

// 0x20 bytes, as far as is known
struct S_0029C064_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x20 bytes, as far as is known
class nw::anim::ResAnim
{
public:
    u8 unk0[0x10];
    u8 mLoopMode; // 10
    u8 unk11[0x3];
    f32 mFrameNum; // 14
    s32 mMemberNum; // 18
    s32 mMembersOffset; // 1C
};

// 0x40 bytes, as far as is known
struct S_003424C0__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_003424C0_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// Works out the value of one animated member at a frame.
// 0x4 bytes, as far as is known
class nw::anim::ResMemberAnimPtr
{
public:
    u32 evaluateVector3(sead::Vector3f* out, u32 flags, f32 frame); // 00342364
    s32 getValueSize(); // 00342454
    void copyResult(void* out, void* result); // 003424C0
    u32 evaluate(void* out, u32 flags, nw::math::Transform3* original, f32 frame); // 00342618
    u32 evaluateRgbaColor(sead::Color4f* out, u32 flags, f32 frame); // 00342884
    u32 evaluateTransform(nw::gfx::CalculatedTransform* out, u32 flags, nw::math::Transform3* original, f32 frame); // 003429B4

    nw::anim::ResMemberAnim* mAnim; // 0
};

// The value that an animation gives one member at some frame. mFlags has a bit for every component that was set; the value itself follows, its size depends on its type.
// 0x38 bytes, as far as is known
class nw::gfx::AnimResult
{
public:
    s32 unk0; // 0
    u32 mFlags; // 4
    sead::Matrix34f unk8; // 8
};

// What an animation does with one member. mFlags says of every component whether it is left out, constant (its value is in mValues) or has a curve (mValues holds the offset to it, counted from there).
// 0x34 bytes, as far as is known
class nw::anim::ResMemberAnim
{
public:
    u32 mFlags; // 0
    u8 unk4[0x4];
    AnimPrimitiveType mPrimitiveType; // 8
    f32 mValues[10]; // C
};

extern void* sSegmentFuncs[27];
