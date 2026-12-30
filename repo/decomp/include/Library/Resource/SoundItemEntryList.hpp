#pragma once

#include "Types.hpp"

struct S_001D7DD4_4;
namespace al { class SeadAudioPlayer; }
namespace al { class SoundItemEntry; }
namespace al { class SoundItemEntryList; }

// 0xc bytes, as far as is known
struct S_001D7DD4_4
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The sounds that were requested in advance.
// 0xc bytes, as far as is known
class al::SoundItemEntryList
{
public:
    SoundItemEntryList(); // 00103978
    void clear(); // 001CD458
    al::SoundItemEntry* find(s32 itemId); // 002514BC
    al::SoundItemEntry* add(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player); // 002513F8

    s32 mMaxEntryNum; // 0
    al::SoundItemEntry* mEntries; // 4
    s32 mEntryNum; // 8
};

namespace al { bool loadSoundItem(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player); } // 001C8194
