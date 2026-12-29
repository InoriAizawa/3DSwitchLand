#pragma once

#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0033FF04;
struct S_0033FF0C;
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundStartInfo; } }
namespace sead { class AudioDataMgr; }
namespace sead { class AudioPlayer; }
namespace sead { class SoundHeap; }
namespace sead { class SoundPlayerHandle; }

// 0x8 bytes, as far as is known
struct S_0033FF04
{
    u8 unk0[0x4];
    S_0033FF0C* unk4; // 4
};

// sead's sound player: an nw::snd::SoundArchivePlayer with the data manager that loads for it.
// 0xc0 bytes
class sead::AudioPlayer : public sead::AudioPlayerBase, public nw::snd::SoundArchivePlayer
{
public:
    SEAD_RTTI_OVERRIDE(sead::AudioPlayer, sead::AudioPlayerBase);
    AudioPlayer(); // 002DC97C
    virtual void initialize(); // 002DC7A8 v04
    virtual void finalize(); // 002DC8B0 v08
    virtual void update(); // 002DC838 v0C
    virtual SoundStartResult setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHold, nw::snd::SoundStartInfo* startInfo); // v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual const char* getItemLabel(u32 itemId); // 0036E1E4 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    void stopAll(s32 fadeFrames); // 002DC864
    sead::SoundPlayerHandle* getPlayerHandle(sead::SoundPlayerHandle* handle, s32 index); // 002586E4
    sead::SoundPlayerHandle* getPlayerHandleById(sead::SoundPlayerHandle* handle, s32 playerId); // 001E2D64
    s32 getItemId(const sead::SafeString& name); // 002401D4
    const char* getItemName(s32 itemId); // 00336A40
    void setup(u32 extraStreamBufferSize, sead::Heap* heap); // 002DC7AC
    void createSoundHeap(u32 size, sead::Heap* heap); // 002E05B0

    void* mSetupBuffer; // AC
    void* mStreamBuffer; // B0
    sead::AudioDataMgr* mAudioDataMgr; // B4
    sead::SoundHeap* mSoundHeap; // B8
    u8 unkBC; // BC
    u8 unkBD[0x3];
};
