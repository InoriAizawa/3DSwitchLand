#pragma once

#include "Library/Resource/FileLoadEntry.hpp"
#include "Types.hpp"

struct S_C_003D6478_94;
struct S_C_003D6478_94_0;
namespace al { class SeadAudioPlayer; }
namespace al { class SoundItemEntry; }

// 0xc bytes, as far as is known
struct S_C_003D6478_94_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D6478_94
{
    S_C_003D6478_94_0* unk0; // 0
};

// 0x9c bytes, as far as is known
class al::SoundItemEntry : public al::FileLoadEntry
{
public:
    SoundItemEntry(); // 001053BC
    virtual void load(); // 0024FB9C v00
    void request(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player); // 001CB654
    void clear(); // 001CB660

    s32 mItemId; // 8C
    s32 mLoadFlag; // 90
    al::SeadAudioPlayer* mAudioPlayer; // 94
    bool mIsLoaded; // 98
    u8 unk99[0x3];
};
