#pragma once

#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/BankFile/BankRegionType.hpp"
#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { namespace internal { class BankFileInfo; } } }
namespace nw { namespace snd { namespace internal { class BankInstrument; } } }
namespace nw { namespace snd { namespace internal { class BankKeyRegion; } } }
namespace nw { namespace snd { namespace internal { class BankVelocityRegion; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }
namespace nw { namespace snd { namespace internal { class SequenceNoteOnCallback; } } }
namespace nw { namespace snd { namespace internal { class VelocityRegionInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveFileChannelInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveFileInfo; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class NoteOnInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }

// 0x18 bytes, as far as is known
class nw::snd::internal::VelocityRegionInfo
{
public:
    u32 mWaveArchiveId; // 0
    s32 mWaveIndex; // 4
    f32 mPitch; // 8
    nw::snd::internal::AdshrCurve mAdshr; // C
    u8 mOriginalKey; // 11
    u8 mVolume; // 12
    u8 mPan; // 13
    bool mIsIgnoreNoteOff; // 14
    u8 mKeyGroup; // 15
    u8 mInterpolationType; // 16
    u8 unk17[0x1];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::BankVelocityRegion
{
public:
    s32 getKeyGroup(); // 003419A4
    nw::snd::internal::AdshrCurve* getAdshrCurve(); // 003419CC
    s32 getOriginalKey(); // 00341A0C
    bool isIgnoreNoteOff(); // 00341A34
    void* getAllParameters(); // 00341A5C
    s32 getInterpolationType(); // 00341A74
    s32 getPan(); // 00341A9C
    f32 getPitch(); // 00341AC4
    s32 getVolume(); // 00341B34

    s32 mWaveIdIndex; // 0
    nw::snd::internal::OptionalParameters mOptions; // 4
};

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveFileChannelInfo
{
public:
    void* getAdpcmInfo(); // 00341D34
    void* getSampleData(void* data); // 00341D40

    u8 unk0[0x4];
    s32 mDataOffset; // 4
    u8 unk8[0x4];
    s32 mAdpcmInfoOffset; // C
};

// 0x20 bytes, as far as is known
class nw::snd::internal::WaveFileInfo
{
public:
    nw::snd::internal::WaveFileChannelInfo* getChannelInfo(s32 index); // 00341D4C

    u8 mEncoding; // 0
    bool mIsLoop; // 1
    u8 unk2[0x2];
    s32 mSampleRate; // 4
    s32 mLoopStartFrame; // 8
    s32 mLoopEndFrame; // C
    u8 unk10[0x4];
    s32 mChannelCount; // 14
    u8 unk18[0x4];
    s32 unk1C; // 1C
};

// 0x10 bytes, as far as is known
class nw::snd::internal::BankFileInfo
{
public:
    nw::snd::internal::BankInstrument* getInstrument(s32 programNo); // 00341948
    void* getWaveIdTable(); // 0034198C
    void* getInstrumentTable(); // 00341998

    u8 unk0[0x4];
    s32 mWaveIdTableOffset; // 4
    u8 unk8[0x4];
    s32 mInstrumentTableOffset; // C
};

// 0x8 bytes, as far as is known
class nw::snd::internal::BankInstrument
{
public:
    nw::snd::internal::BankKeyRegion* getKeyRegion(s32 key); // 00341870

    BankRegionType mRegionType; // 0
    u8 unk2[0x2];
    s32 mRegionsOffset; // 4
};

// 0x8 bytes, as far as is known
class nw::snd::internal::BankKeyRegion
{
public:
    nw::snd::internal::BankVelocityRegion* getVelocityRegion(s32 velocity); // 00341B5C

    BankRegionType mRegionType; // 0
    u8 unk2[0x2];
    s32 mRegionsOffset; // 4
};

// 0x8 bytes, as far as is known
class nw::snd::internal::SequenceNoteOnCallback
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual nw::snd::internal::driver::Channel* noteOn(nw::snd::internal::driver::SequenceSoundPlayer* player, s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info); // 002BCA54 v08

    nw::snd::SoundArchivePlayer* mSoundArchivePlayer; // 4
};

namespace nw { namespace snd { namespace internal { nw::snd::internal::driver::Channel* startBankChannel(void* unused, void* bankFile, nw::snd::internal::driver::NoteOnInfo* info, nw::snd::SoundArchive* archive, nw::snd::SoundArchivePlayer* player, nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager); } } } // 003407D4
