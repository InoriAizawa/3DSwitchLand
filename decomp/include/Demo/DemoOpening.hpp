#pragma once

#include "Demo/DemoBase.hpp"
#include "Types.hpp"

class DemoOpening;
class DemoOpeningNrvCut1;
class DemoOpeningNrvCut2;
class DemoOpeningNrvCut3;
class DemoOpeningNrvEnd;
class DemoOpeningNrvPhoto;
class DemoOpeningNrvPhotoEnd;
class DemoOpeningNrvWipeClose;
class DualWipe;
struct S_C_003CBB24_14;
struct S_C_003CBB24_14_0;
namespace al { class ActorInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// 0x4 bytes, as far as is known
struct S_C_003CBB24_14
{
    S_C_003CBB24_14_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003CBB24_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The opening: three cuts, with the letter's photo after the second one.
// 0x20 bytes
class DemoOpening : public DemoBase
{
public:
    DemoOpening(const char* stageName); // 0016AB34
    virtual void init(const al::ActorInitInfo& info); // 0016A9AC v0C
    virtual void start(); // 0016AB08 v10
    virtual void control(); // 0016AB30 v1C

    al::SimpleLayoutAppearWaitEnd* mGuideButton; // 14
    DualWipe* mBlackFade; // 18
    DualWipe* mWhiteFade; // 1C
};

extern DemoOpeningNrvCut1 sDemoOpeningNrvCut1;
extern DemoOpeningNrvWipeClose sDemoOpeningNrvWipeClose;
extern DemoOpeningNrvCut2 sDemoOpeningNrvCut2;
extern DemoOpeningNrvPhoto sDemoOpeningNrvPhoto;
extern DemoOpeningNrvPhotoEnd sDemoOpeningNrvPhotoEnd;
extern DemoOpeningNrvCut3 sDemoOpeningNrvCut3;
extern DemoOpeningNrvEnd sDemoOpeningNrvEnd;
