#pragma once

#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Library/Nw/WaveChannelInfo.hpp"
#include "Types.hpp"

struct S_0033E358___;
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundData; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundFileInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundFileNote; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundNoteInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundParam; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x18 bytes, as far as is known
class nw::snd::internal::WaveSoundNoteInfo
{
public:
    s32 mWaveArchiveId; // 0
    s32 mWaveIndex; // 4
    nw::snd::internal::AdshrCurve mAdshr; // 8
    u8 mOriginalKey; // D
    u8 mPan; // E
    u8 mSurroundPan; // F
    u8 mVolume; // 10
    u8 unk11[0x3];
    f32 mPitch; // 14
};

// 0x74 bytes, as far as is known
class nw::snd::internal::WaveInfo
{
public:
    u8 mSampleFormat; // 0
    bool mIsLoop; // 1
    u8 unk2[0x2];
    s32 mChannelCount; // 4
    s32 mSampleRate; // 8
    s32 mLoopStartFrame; // C
    s32 mLoopEndFrame; // 10
    nw::snd::internal::WaveChannelInfo mChannels[2]; // 14
};

// 0x14 bytes, as far as is known
struct S_0033E358___
{
    nw::ut::BinaryFileHeader* unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
class nw::snd::internal::WaveSoundFileInfo
{
public:
    void getSendValue(u8* outMainSend, u8* outFxSends, u32 fxNum); // 0033E620
    nw::snd::internal::AdshrCurve* getAdshrCurve(); // 0033E6E8
    s32 getSurroundPan(); // 0033E724
    s32 getPan(); // 0033E748
    f32 getPitch(); // 0033E76C

    nw::snd::internal::OptionalParameters mOptions; // 0
};

// 0x18 bytes, as far as is known
class nw::snd::internal::WaveSoundData
{
public:
    nw::snd::internal::WaveSoundFileNote* getNote(u32 index); // 0033E5E0
    nw::snd::internal::WaveSoundFileInfo* getInfo(); // 0033E614

    u8 unk0[0x4];
    s32 mInfoOffset; // 4
    u8 unk8[0xc];
    s32 mNoteTableOffset; // 14
};

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveSoundParam
{
public:
    f32 mPitch; // 0
    nw::snd::internal::AdshrCurve mAdshr; // 4
    u8 mPan; // 9
    u8 mSurroundPan; // A
    u8 mMainSend; // B
    u8 mFxSends[2]; // C
    u8 unkE[0x2];
};

extern nw::snd::internal::AdshrCurve sWaveSoundDefaultAdshrCurve;
