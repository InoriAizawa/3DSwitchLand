#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class PlayerSoundReplacer;
struct S_001DE020_0;
namespace al { class Se; }
namespace al { class SoundDirector; }
namespace al { class SoundListenerList; }
namespace al { class SoundModifier; }

// 0x24 bytes, as far as is known
struct S_001DE020_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// Updates all 3D sounds and stops those over the limits.
// 0x24 bytes, as far as is known
class al::SoundDirector
{
public:
    SoundDirector(s32 maxModifierNum); // 001DE280
    void addModifier(al::SoundModifier* modifier); // 001DE088
    void update(); // 001DE0D8
    void removeModifier(al::SoundModifier* modifier); // 00266F54
    void addSound(al::Se* se); // 001DDFC4
    void removeSound(al::Se* se); // 001DE020

    sead::ListNode mList; // 0
    s32 mSoundNum; // 8
    al::SoundListenerList* mListenerList; // C
    s32 mPlayingBitFlag; // 10
    PlayerSoundReplacer* mPlayerSoundReplacer; // 14
    sead::PtrArray<al::SoundModifier> mModifiers; // 18
};
