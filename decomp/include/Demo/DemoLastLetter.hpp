#pragma once

#include "Demo/DemoBase.hpp"
#include "Types.hpp"

class DemoLastLetter;
class DemoLastLetterNrvCut;
struct S_C_003CE688_14;
struct S_C_003CE688_14_0;
namespace al { class ActorInitInfo; }
namespace al { class AudioKeeper; }
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace al { class WipeSimple; }

// 0x4 bytes, as far as is known
struct S_C_003CE688_14
{
    S_C_003CE688_14_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003CE688_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The letter after the end roll: a cut, then the photo until the player presses A.
// 0x24 bytes
class DemoLastLetter : public DemoBase
{
public:
    DemoLastLetter(const char* stageName); // 0018CFE0
    virtual void init(const al::ActorInitInfo& info); // 0018CE38 v0C
    virtual void start(); // 0018CFB4 v10
    virtual void control(); // 0018CFDC v1C

    al::SimpleLayoutAppearWaitEnd* mGuideAButton; // 14
    al::WipeSimple* mWipeFadeBlack; // 18
    al::WipeSimple* mWipeRing; // 1C
    al::AudioKeeper* mAudioKeeper; // 20
};

extern DemoLastLetterNrvCut sDemoLastLetterNrvCut;
