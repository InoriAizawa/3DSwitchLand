#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

struct S_002C0EFC_4;
namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace nw { namespace snd { namespace internal { class ExternalSoundPlayer; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::ExternalSoundPlayer
{
public:
    ExternalSoundPlayer(); // 002C10E4
    ~ExternalSoundPlayer(); // 002C1104
    void setPlayableSoundCount(s32 count); // 002C0FA4
    bool canPlaySound(s32 priority); // 002C0F50
    nw::snd::internal::BasicSound* getLowestPrioritySound(); // 002C101C
    bool appendSound(nw::snd::internal::BasicSound* sound); // 002C0E20
    void finalize(nw::snd::SoundActor* actor); // 002C1074
    void removeSound(nw::snd::internal::BasicSound* sound); // 00229964
    void stopAllSound(s32 fadeFrames); // 002C0EFC

    nw::ut::internal::LinkListImpl mSoundList; // 0
    s32 mPlayableCount; // C
};

// 0x4 bytes, as far as is known
struct S_002C0EFC_4
{
    S_002C0EFC_4* unk0; // 0
};

extern u8 data_003D7100[];
extern u8 data_003D7120[];
