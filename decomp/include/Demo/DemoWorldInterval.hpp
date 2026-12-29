#pragma once

#include "Demo/DemoBase.hpp"
#include "Types.hpp"

class DemoWorldInterval;
class DemoWorldIntervalNrvDemo;
class DemoWorldIntervalNrvEnd;
class DualWipe;
struct S_C_003D035C_14;
struct S_C_003D035C_14_0;
namespace al { class ActorInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// 0x4 bytes, as far as is known
struct S_C_003D035C_14
{
    S_C_003D035C_14_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003D035C_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The demo between two worlds. Some have a photo that stays until the player goes on.
// 0x24 bytes
class DemoWorldInterval : public DemoBase
{
public:
    DemoWorldInterval(const char* stageName); // 001A2E30
    virtual void init(const al::ActorInitInfo& info); // 001A2C90 v0C
    virtual void start(); // 001A2DEC v10
    virtual void control(); // 001A2E2C v1C

    al::SimpleLayoutAppearWaitEnd* mGuideButton; // 14
    DualWipe* mBlackFade; // 18
    DualWipe* mWhiteFade; // 1C
    bool mIsRestoreBgmLate; // 20
    bool mIsSpecial; // 21
    u8 unk22[0x2];
};

extern DemoWorldIntervalNrvDemo sDemoWorldIntervalNrvDemo;
extern DemoWorldIntervalNrvEnd sDemoWorldIntervalNrvEnd;
