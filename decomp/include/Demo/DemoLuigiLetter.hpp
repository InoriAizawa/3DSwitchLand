#pragma once

#include "Demo/DemoBase.hpp"
#include "Types.hpp"

class DemoLuigiLetter;
class DemoLuigiLetterNrvCut;
class DemoLuigiLetterNrvEnd;
class DemoLuigiLetterNrvPhoto;
struct S_C_003CED80_14;
struct S_C_003CED80_14_0;
namespace al { class ActorInitInfo; }
namespace al { class AudioKeeper; }
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace al { class WipeSimple; }

// 0x4 bytes, as far as is known
struct S_C_003CED80_14
{
    S_C_003CED80_14_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003CED80_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The demo in which a letter from Luigi arrives: a cut, then the photo until the player presses A.
// 0x24 bytes
class DemoLuigiLetter : public DemoBase
{
public:
    DemoLuigiLetter(const char* stageName); // 001954FC
    virtual void init(const al::ActorInitInfo& info); // 00195354 v0C
    virtual void start(); // 001954D0 v10
    virtual void control(); // 001954F8 v1C

    al::SimpleLayoutAppearWaitEnd* mGuideAButton; // 14
    al::WipeSimple* mWipeFadeBlack; // 18
    al::WipeSimple* mWipeRing; // 1C
    al::AudioKeeper* mAudioKeeper; // 20
};

extern DemoLuigiLetterNrvCut sDemoLuigiLetterNrvCut;
extern DemoLuigiLetterNrvPhoto sDemoLuigiLetterNrvPhoto;
extern DemoLuigiLetterNrvEnd sDemoLuigiLetterNrvEnd;
