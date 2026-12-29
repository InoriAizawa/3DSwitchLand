#pragma once

#include "Library/Nw/UnifiedHermite96Key.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0020546C_8;
struct S_00205654_;
struct S_00205654___44;
struct S_00205654___60;
struct S_00205654___60_0;
struct S_0020646C;
namespace nngx { class TextureImage; }
namespace nw { namespace anim { class Hermite64Key; } }
namespace nw { namespace anim { class ResFloatSegment; } }
namespace nw { namespace anim { class UnifiedHermite32Key; } }
namespace nw { namespace anim { class UnifiedHermite32Segment; } }
namespace nw { namespace anim { class UnifiedHermite96Segment; } }
namespace nw { namespace ut { class Rect; } }
namespace sead { class SafeStringIterator; }

// 0x4 bytes, as far as is known
struct S_00205654_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class nw::anim::Hermite64Key
{
public:
    u32 mFrameAndValue; // 0
    s16 mInSlope; // 4
    s16 mOutSlope; // 6
};

// 0x4 bytes, as far as is known
class nw::anim::UnifiedHermite32Key
{
public:
    u8 mFrame; // 0
    u8 mValueLow; // 1
    u8 mValueHighSlopeLow; // 2
    s8 mSlopeHigh; // 3
};

// 0x10 bytes, as far as is known
class nw::ut::Rect
{
public:
    Rect() {}
    Rect(const Rect& other) : mLeft(other.mLeft), mTop(other.mTop), mRight(other.mRight), mBottom(other.mBottom) {}
    f32 mLeft; // 0
    f32 mTop; // 4
    f32 mRight; // 8
    f32 mBottom; // C
};

// 0x8 bytes, as far as is known
struct S_0020646C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2c bytes, as far as is known
struct S_00205654___44
{
    s32 unk0; // 0
    u16 unk4; // 4
    u8 unk6[0x26];
};

// 0x1c bytes, as far as is known
class nw::anim::UnifiedHermite32Segment
{
public:
    nw::anim::UnifiedHermite32Key* findKey(f32 frame); // 00205DC0
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 00393870
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 00393C58
    f32 calcHermite(nw::anim::ResFloatSegment* segment, f32 frame); // 00394150

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    f32 mValueScale; // 8
    f32 mValueOffset; // C
    f32 mFrameScale; // 10
    nw::anim::UnifiedHermite32Key mKeys[1]; // 14
    u8 unk18[0x4];
};

// 0x14 bytes, as far as is known
class nw::anim::UnifiedHermite96Segment
{
public:
    nw::anim::UnifiedHermite96Key* findKey(f32 frame); // 00205C4C
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 003938CC
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 00393E28
    f32 calcHermite(nw::anim::ResFloatSegment* segment, f32 frame); // 00394358

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    nw::anim::UnifiedHermite96Key mKeys[1]; // 8
};

// 0x10 bytes, as far as is known
struct S_00205654___60_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
class sead::SafeStringIterator
{
public:
    s32 unk0; // 0
    sead::SafeString* mString; // 4
    s32 mIndex; // 8
};

// 0x4 bytes, as far as is known
struct S_0020546C_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00205654___60
{
    S_00205654___60_0* unk0; // 0
};

namespace sead { namespace StringUtil { bool tryParseBase(s32* base, sead::SafeStringIterator* iterator, const sead::SafeString& string); } } // 0020546C
namespace sead { namespace StringUtil { void parseSign(s32* sign, sead::SafeStringIterator* iterator); } } // 002055B4
namespace nw { namespace anim { f32 interpolateHermite(f32 value0, f32 slope0, f32 value1, f32 slope1, f32 frame, f32 duration); } } // 00205A70
namespace nngx { void addMipmapRequest(u32 srcAddress, u32 dstAddress, s32 width, s32 height, s32 format); } // 00205EE0
namespace nngx { bool allocateTextureImage(s32 memoryFlags, nngx::TextureImage* image); } // 00205F9C
namespace nngx { void detachShader(s32 program, s32 shader); } // 0020612C
namespace nngx { void destroyProgram(s32 program); } // 002062D8
namespace nngx { void setUniformInts(s32 location, s32* values, s32 componentNum, s32 count); } // 0020646C

extern void* sNngxDeallocator;
extern s32 sNextShaderId;
