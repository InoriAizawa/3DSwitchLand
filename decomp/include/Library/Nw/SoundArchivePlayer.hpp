#pragma once

#include "Library/Nw/MmlParser.hpp"
#include "Library/Nw/MmlSequenceTrackAllocator.hpp"
#include "Library/Nw/SequenceNoteOnCallback.hpp"
#include "Library/Nw/SoundInstanceManager.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Library/Nw/WaveSoundCallback.hpp"
#include "Library/Sead/AudioInitializer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SequenceDataInfo; } }
namespace nw { namespace snd { class SequenceSoundInfo; } }
namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundInfo; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { class SoundStartInfo; } }
namespace nw { namespace snd { class WaveSoundInfo; } }
namespace nw { namespace snd { namespace internal { class AmbientInfo; } } }
namespace nw { namespace snd { namespace internal { class SequenceSound; } } }
namespace nw { namespace snd { namespace internal { class WaveSound; } } }

// 0xa8 bytes, as far as is known
class nw::snd::SoundArchivePlayer
{
public:
    SoundArchivePlayer(); // 002BD4CC
    virtual s32 sf00() { return 0; } // never called: not in the game, v00
    virtual s32 sf04() { return 0; } // never called: not in the game, v04
    virtual SoundStartResult setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHold, nw::snd::SoundStartInfo* startInfo); // 002BC728 v08
    virtual u32 getSoundId(const char* label); // 002BC720 v0C
    SoundStartResult setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::internal::AmbientInfo* ambientInfo, nw::snd::SoundActor* actor, bool isHold, nw::snd::SoundStartInfo* startInfo); // 0022B6E0
    SoundStartResult prepareWaveSound(nw::snd::internal::WaveSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::WaveSoundInfo* waveSoundInfo, s32 startOffsetType, s32 startOffset); // 002BC8B8
    SoundStartResult prepareSequenceSound(nw::snd::internal::SequenceSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::SequenceSoundInfo* sequenceSoundInfo, s32 startOffsetType, s32 startOffset, nw::snd::SequenceDataInfo* dataInfo); // 002BCAF0
    nw::snd::SoundPlayer* getSoundPlayer(u32 itemId); // 00240334
    bool setupSoundPlayers(nw::snd::SoundArchive* archive, void** buffer, void* bufferEnd); // 002BC590
    bool setupInstances(nw::snd::SoundArchive* archive, void* buffer, u32 size); // 002BD280
    u32 getRequiredMemorySize(nw::snd::SoundArchive* archive); // 002BC764
    u32 getRequiredStreamBufferSize(nw::snd::SoundArchive* archive); // 002BCE30
    void update(); // 002BCE60
    void finalize(); // 002BD174
    bool isAvailable(); // 0033E32C
    bool initialize(nw::snd::SoundArchive* archive, nw::snd::SoundDataManager* dataManager, void* setupBuffer, u32 setupBufferSize, void* streamBuffer, u32 streamBufferSize); // 002BC4A0
    void* getFileAddress(u32 fileId); // 0033E448

    nw::snd::SoundArchive* mSoundArchive; // 4
    nw::snd::internal::SequenceNoteOnCallback mSequenceCallback; // 8
    nw::snd::internal::WaveSoundCallback mWaveSoundCallback; // 10
    s32 mSequenceUserProcCallback; // 18
    s32 mSequenceUserProcArg; // 1C
    s32 mSoundPlayerCount; // 20
    nw::snd::SoundPlayer* mSoundPlayers; // 24
    nw::snd::internal::SoundInstanceManager mSequenceSoundInstances; // 28
    nw::snd::internal::SoundInstanceManager mWaveSoundInstances; // 40
    nw::snd::internal::SoundInstanceManager mStreamSoundInstances; // 58
    nw::snd::internal::driver::MmlSequenceTrackAllocator* mSequenceTrackAllocator; // 70
    nw::snd::internal::driver::MmlSequenceTrackAllocator mMmlSequenceTrackAllocator; // 74
    nw::snd::internal::driver::StreamBufferPool mStreamBufferPool; // 80
    nw::snd::internal::driver::MmlParser mMmlParser; // 98
    s32 mSetupBuffer; // 9C
    s32 mSetupBufferSize; // A0
    nw::snd::SoundDataManager* mSoundDataManager; // A4
};
