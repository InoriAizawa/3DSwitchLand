#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class KinopioHousePresentMessageNrvMessage;
struct S_001464F4_0;
struct S_001465F4_0;
class WindowMessageNrvAppear;
namespace al { class NerveKeeper; }
namespace cfl { class StoreData; }

// 0x8 bytes, as far as is known
struct S_001464F4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001465F4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
class KinopioHousePresentMessageNrvMessage : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00372B4C v00

};

namespace rp { void startMessageWindowWithMii(const char* category, const char* label, cfl::StoreData* mii, s32 color, bool isWaitPuppet); } // 002D0C94
namespace rp { void startTextWindowWithMii(const char16* text, cfl::StoreData* mii, s32 color, bool isWaitPuppet); } // 002D13BC

extern WindowMessageNrvAppear sWindowMessageNrvAppear;
