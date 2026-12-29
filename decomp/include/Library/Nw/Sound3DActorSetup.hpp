#pragma once

#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Library/Nw/SoundType.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0034012C__4;
struct S_00340188_4;
namespace nw { namespace snd { class Sound3DInfo; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class StreamSoundInfo; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveSequenceEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveSoundEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveWaveEntry; } } }

// Where a sound is and how it fades with the distance.
// 0x2c bytes, as far as is known
class nw::snd::Sound3DParam
{
public:
    Sound3DParam(); // 002BAB84

    sead::Vector3f mPosition; // 0
    sead::Vector3f mVelocity; // C
    u32 mControlFlags; // 18
    s32 mActorUserParam; // 1C
    s32 mSoundUserParam; // 20
    f32 mDecayRatio; // 24
    u8 mDecayCurve; // 28
    u8 mDopplerFactor; // 29
    u8 unk2A[0x2];
};

// 0xc bytes, as far as is known
class nw::snd::Sound3DInfo
{
public:
    u32 mControlFlags; // 0
    f32 mDecayRatio; // 4
    u8 mDecayCurve; // 8
    u8 mDopplerFactor; // 9
    u8 unkA[0x2];
};

// 0x18 bytes, as far as is known
class nw::snd::internal::SoundArchiveSoundEntry
{
public:
    SoundType getSoundType(); // 002149EC
    nw::snd::internal::SoundArchiveWaveEntry* getWaveSoundInfo(); // 0033F8B0
    nw::snd::StreamSoundInfo* getStreamSoundInfo(); // 0033F8E4
    nw::snd::internal::SoundArchiveSequenceEntry* getSequenceSoundInfo(); // 0033F8F0
    s32 getPlayerPriority(); // 0033F8BC
    s32 getPanMode(); // 0033F7CC
    s32 getPanCurve(); // 0033F7F0
    s32 getActorPlayerId(); // 0033F888
    bool isFrontBypass(); // 0033F83C
    s32 getUserParam(); // 0033F818
    void* getSound3dInfo(); // 0033F860

    s32 mFileId; // 0
    s32 mPlayerId; // 4
    u8 mVolume; // 8
    u8 unk9[0x3];
    u16 mDetailType; // C
    u8 unkE[0x2];
    s32 mDetailOffset; // 10
    nw::snd::internal::OptionalParameters mOptions; // 14
};

// 0x40 bytes, as far as is known
struct S_0034012C__4
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_00340188_4
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};
