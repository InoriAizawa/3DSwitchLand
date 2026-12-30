#pragma once

#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/Hermite128Key.hpp"
#include "Library/Nw/Hermite48Key.hpp"
#include "Library/Nw/IntStep16Key.hpp"
#include "Library/Nw/IntStep32Key.hpp"
#include "Library/Nw/IntStep64Key.hpp"
#include "Library/Nw/StepLinear64Key.hpp"
#include "Library/Nw/UnifiedHermite48Key.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class Hermite128Segment; } }
namespace nw { namespace anim { class Hermite48Segment; } }
namespace nw { namespace anim { class Hermite64Segment; } }
namespace nw { namespace anim { class IntStep16Segment; } }
namespace nw { namespace anim { class IntStep32Segment; } }
namespace nw { namespace anim { class IntStep64Segment; } }
namespace nw { namespace anim { class ResFloatSegment; } }
namespace nw { namespace anim { class StepLinear32Segment; } }
namespace nw { namespace anim { class StepLinear64Segment; } }
namespace nw { namespace anim { class UnifiedHermite48Segment; } }

// 0x1c bytes, as far as is known
class nw::anim::Hermite64Segment
{
public:
    nw::anim::Hermite64Key* findKey(f32 frame); // 00205ABC
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 0039390C
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 00393F88
    f32 calcHermite(nw::anim::ResFloatSegment* segment, f32 frame); // 003944DC

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    f32 mValueScale; // 8
    f32 mValueOffset; // C
    f32 mFrameScale; // 10
    nw::anim::Hermite64Key mKeys[1]; // 14
};

// 0x1c bytes, as far as is known
class nw::anim::Hermite48Segment
{
public:
    nw::anim::Hermite48Key* findKey(f32 frame); // 00205B94
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 003938DC
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 00393EA0
    f32 calcHermite(nw::anim::ResFloatSegment* segment, f32 frame); // 003943C4

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    f32 mValueScale; // 8
    f32 mValueOffset; // C
    f32 mFrameScale; // 10
    nw::anim::Hermite48Key mKeys[1]; // 14
    u8 unk1A[0x2];
};

// 0x1c bytes, as far as is known
class nw::anim::UnifiedHermite48Segment
{
public:
    nw::anim::UnifiedHermite48Key* findKey(f32 frame); // 00205CFC
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 003938A4
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 00393D48
    f32 calcHermite(nw::anim::ResFloatSegment* segment, f32 frame); // 00394264

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    f32 mValueScale; // 8
    f32 mValueOffset; // C
    f32 mFrameScale; // 10
    nw::anim::UnifiedHermite48Key mKeys[1]; // 14
    u8 unk1A[0x2];
};

// 0xc bytes, as far as is known
class nw::anim::IntStep16Segment
{
public:
    s32 calcStep(f32 frame); // 00393528

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    nw::anim::IntStep16Key mKeys[1]; // 8
    u8 unkA[0x2];
};

// 0xc bytes, as far as is known
class nw::anim::IntStep32Segment
{
public:
    s32 calcStep(f32 frame); // 003935B0

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    nw::anim::IntStep32Key mKeys[1]; // 8
};

// 0x10 bytes, as far as is known
class nw::anim::IntStep64Segment
{
public:
    s32 calcStep(f32 frame); // 00393638

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    nw::anim::IntStep64Key mKeys[1]; // 8
};

// A key has its frame in the low 12 bits and its value in the high 20.
// 0x18 bytes, as far as is known
class nw::anim::StepLinear32Segment
{
public:
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 003936DC
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 003939E0

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    f32 mValueScale; // 8
    f32 mValueOffset; // C
    f32 mFrameScale; // 10
    u32 mKeys[1]; // 14
};

// 0x10 bytes, as far as is known
class nw::anim::StepLinear64Segment
{
public:
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 003937CC
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 00393B6C

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    nw::anim::StepLinear64Key mKeys[1]; // 8
};

// 0x18 bytes, as far as is known
class nw::anim::Hermite128Segment
{
public:
    f32 calcStep(nw::anim::ResFloatSegment* segment, f32 frame); // 00393938
    f32 calcLinear(nw::anim::ResFloatSegment* segment, f32 frame); // 00394060
    f32 calcHermite(nw::anim::ResFloatSegment* segment, f32 frame); // 003945CC

    u16 mKeyNum; // 0
    u8 unk2[0x2];
    f32 mInverseDuration; // 4
    nw::anim::Hermite128Key mKeys[1]; // 8
};
