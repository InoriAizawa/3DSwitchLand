#pragma once

#include "Library/Nw/Channel.hpp"
#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Types.hpp"

struct S_002287E0_30;
struct S_00228CA0;
struct S_00228CA0_0;
namespace nn { namespace snd { class Voice; } }
namespace nn { namespace snd { class WaveBuffer; } }
namespace nw { namespace anim { class ResFloatCurve; } }
namespace nw { namespace snd { namespace internal { class CurveLfo; } } }
namespace nw { namespace snd { namespace internal { class PanInfo; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class ChannelManager; } } } }

// A curve of an animation: one value over time, made of segments of keys.
// 0x18 bytes, as far as is known
class nw::anim::ResFloatCurve
{
public:
    f32 evaluate(f32 frame); // 002285F4
    f32 wrapFrame(f32 frame); // 002286F8
    s32 evaluateInt(f32 frame); // 002C9564
    bool evaluateBool(f32 frame); // 002C95A4
    f32 evaluateSum(f32 frame); // 002C9CE8

    f32 mStartFrame; // 0
    f32 mEndFrame; // 4
    u8 mPreRepeatMethod; // 8
    u8 mPostRepeatMethod; // 9
    u8 unkA[0x2];
    u32 mFlags; // C
    s32 mSegmentNum; // 10
    s32 mSegmentOffsets[1]; // 14
};

// A slow swinging that changes a channel's pitch, volume or pan.
// 0x18 bytes, as far as is known
class nw::snd::internal::CurveLfo
{
public:
    void update(s32 msec); // 002C89C8
    f32 getValue(); // 00228904
    void reset(); // 002C89B0

    nw::snd::internal::CurveLfoParam mParam; // 0
    u32 mDelayCounter; // 10
    f32 mCounter; // 14
};

// 0x14 bytes, as far as is known
struct S_00228CA0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x1fac bytes, as far as is known
struct S_00228CA0
{
    S_00228CA0_0* unk0; // 0
    nw::ut::internal::LinkListNode unk4; // 4
    u8 unkC[0xbc];
    u16 unkC8; // C8
    u8 unkCA[0x6];
    u8 unkD0; // D0
    u8 unkD1[0x3];
    s32 unkD4; // D4
    u8 unkD8[0x4];
    nw::snd::internal::Task unkDC; // DC
    u8 unkF4[0xd28];
    s32 unkE1C; // E1C
    u8 unkE20[0x1188];
    u16 unk1FA8; // 1FA8
    u8 unk1FAA[0x2];
};

// The channels in use and the memory for all of them.
// 0x20 bytes, as far as is known
class nw::snd::internal::driver::ChannelManager
{
public:
    s32 getRequiredMemorySize(s32 channelNum); // 0022B378
    static nw::snd::internal::driver::ChannelManager* getInstance(); // 0022B388
    void initialize(s32 buffer, s32 size); // 002C3290
    void updateAll(); // 002C32D8
    nw::snd::internal::driver::Channel* alloc(); // 002C3328
    void finalize(); // 002C335C
    nw::snd::internal::driver::ChannelManager* destruct(); // 002C33D0
    void free(nw::snd::internal::driver::Channel* channel); // 00228A48

    nw::snd::internal::PoolImpl mFreePool; // 0
    nw::ut::internal::LinkListImpl mChannels; // 4
    bool mIsInitialized; // 10
    u8 unk11[0x3];
    s32 mChannelNum; // 14
    s32 mBuffer; // 18
    s32 mBufferSize; // 1C
};

// 0x3 bytes, as far as is known
class nw::snd::internal::PanInfo
{
public:
    u8 mCurve; // 0
    bool mIsCenterZeroDecibel; // 1
    bool mIsZeroDecibelClamp; // 2
};

// 0x10 bytes, as far as is known
struct S_002287E0_30
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_002287E0_30* unkC; // C
};

f32 floorF(f32 x); // 00228744
namespace nn { namespace snd { void freeVoice(nn::snd::Voice* voice); } } // 00228A84
namespace nw { namespace snd { namespace internal { f32 calcSurroundPanRatio(const nw::snd::internal::PanInfo& panInfo, f32 surroundPan); } } } // 00228A94
namespace nw { namespace snd { namespace internal { f32 calcPanRatio(const nw::snd::internal::PanInfo& panInfo, f32 pan); } } } // 00228B24
namespace nn { namespace snd { void initializeWaveBuffer(nn::snd::WaveBuffer* buffer); } } // 00228DB0
namespace nw { namespace snd { namespace internal { u32 getByteBySample(u32 sampleNum, s32 format); } } } // 00228DD0
