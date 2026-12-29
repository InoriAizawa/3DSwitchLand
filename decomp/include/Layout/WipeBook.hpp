#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D45A0_8;
struct S_C_003D45A0_8_0;
struct S_C_003D45A0_C;
struct S_C_003D45A0_C_0;
class WipeBook;
namespace al { class AudioKeeper; }
namespace al { class LayoutActor; }
namespace al { class LayoutInitInfo; }

// 0xc bytes, as far as is known
struct S_C_003D45A0_8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_003D45A0_C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D45A0_8
{
    S_C_003D45A0_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D45A0_C
{
    S_C_003D45A0_C_0* unk0; // 0
};

// A wipe on both screens that looks like the photo album: it slides in, opens, closes and slides out.
// 0x14 bytes
class WipeBook : public al::NerveExecutor
{
public:
    WipeBook(const char* name, const al::LayoutInitInfo& info); // 0031A03C
    void startOpen(); // 00319E60
    void reset(); // 00319EEC
    bool isOpenEnd(); // 00375AE0
    void startCloseBook(); // 00319DCC
    void startIn(); // 00319F28
    void startOpenBook(); // 00319FD8
    bool isInEnd(); // 00375A9C

    al::LayoutActor* mUpperLayout; // 8
    al::LayoutActor* mLowerLayout; // C
    al::AudioKeeper* mAudioKeeper; // 10
};
