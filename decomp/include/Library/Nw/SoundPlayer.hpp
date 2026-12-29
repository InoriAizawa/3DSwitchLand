#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

struct S_002BD864;
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x48 bytes, as far as is known
class nw::snd::SoundPlayer
{
public:
    SoundPlayer(); // 002BA288
    void stopAllSound(s32 fadeFrames); // 002429DC
    bool canPlaySound(s32 priority); // 002B9FDC
    bool appendSound(nw::snd::internal::BasicSound* sound); // 002B9F38
    void insertPriorityList(nw::snd::internal::BasicSound* sound); // 002B9EC0
    void sortPriorityList(nw::snd::internal::BasicSound* sound); // 002B9E98
    nw::snd::internal::PlayerHeap* allocPlayerHeap(nw::snd::internal::BasicSound* sound); // 002BA0BC
    void freePlayerHeap(nw::snd::internal::BasicSound* sound); // 002BA074
    void appendPlayerHeap(nw::snd::internal::PlayerHeap* heap); // 002BA108
    void removeSound(nw::snd::internal::BasicSound* sound); // 002BD870
    void setPlayableSoundCount(s32 count); // 002BA028
    void update(); // 002BA120

    s32 mSoundCount; // 0
    nw::ut::internal::LinkListNode mSoundList; // 4
    nw::ut::internal::LinkListImpl mPriorityList; // C
    nw::ut::internal::LinkListImpl mHeapList; // 18
    s32 mPlayableSoundCount; // 24
    s32 mPlayableSoundLimit; // 28
    f32 mVolume; // 2C
    f32 mLpfFreq; // 30
    s32 mBiquadFilterType; // 34
    f32 mBiquadFilterValue; // 38
    f32 mMainSend; // 3C
    f32 mFxSends[2]; // 40
};

// 0x18 bytes, as far as is known
struct S_002BD864
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

extern nw::ut::internal::RuntimeTypeInfo sBasicSoundTypeInfo;
