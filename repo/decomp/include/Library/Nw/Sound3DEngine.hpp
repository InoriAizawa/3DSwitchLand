#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002BAD38_10;
struct S_002BADBC;
struct S_002BBD34;
struct S_002BC188;
namespace nw { namespace snd { class Sound3DListener; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { namespace internal { class CalcPanParam; } } }

// 0x28 bytes, as far as is known
struct S_002BADBC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_002BBD34
{
    f32 unk0; // 0
};

// 0x10 bytes, as far as is known
class nw::snd::internal::CalcPanParam
{
public:
    f32 mSpeakerAngleStereo; // 0
    f32 mFrontSpeakerAngle; // 4
    f32 mRearSpeakerAngle; // 8
    f32 mInitPan; // C
};

// 0xc bytes, as far as is known
struct S_002BC188
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002BAD38_10
{
    S_002BAD38_10* unk0; // 0
};

namespace nw { namespace snd { namespace internal { f32 interpolateLinear(f32 x, f32 x0, f32 x1, f32 y0, f32 y1); } } } // 0022AC48
namespace nw { namespace snd { namespace internal { namespace Sound3DCalculator { void calcPanFromAngle(sead::Vector3f* position, f32* pan, f32* surroundPan, f32 interiorSize, f32 distance, f32 panRange, f32 frontSpeakerAngle, f32 rearSpeakerAngle, f32 initPan); } } } } // 002BBD34
namespace nw { namespace snd { namespace internal { namespace Sound3DCalculator { void calcAngleAndDistance(sead::Vector3f* position, f32* angle, f32* distanceRate, f32 distance, f32 interiorSize); } } } } // 002BBF5C
namespace nw { namespace snd { namespace internal { namespace Sound3DCalculator { void calcBiquadFilterValue(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32* biquadFilterValue, f32 distance); } } } } // 002BC020
namespace nw { namespace snd { namespace internal { namespace Sound3DCalculator { void calcVolumeAndPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32* volume, f32 distance, s32* priority); } } } } // 002BC064
namespace nw { namespace snd { namespace internal { namespace Sound3DCalculator { void calcPan(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, nw::snd::internal::CalcPanParam* panParam, f32* pan, f32* surroundPan); } } } } // 002BC11C
namespace nw { namespace snd { namespace internal { namespace Sound3DCalculator { void calcPitch(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, sead::Vector3f* direction, f32 distance, f32* pitch); } } } } // 002BC188
