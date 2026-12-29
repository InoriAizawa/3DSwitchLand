#pragma once

#include "Demo/StartEvent.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
struct S_C_003D0018_6C;
struct S_C_003D0018_6C_0;
class SoundListenerChanger;
class StartEventLuigiPrison;
class StartEventLuigiPrisonNrvHurryUpAppear;
class StartEventLuigiPrisonNrvWaitPuppet;
namespace al { class ActorInitInfo; }
namespace al { class LayoutActor; }
namespace al { class WipeSimple; }

// 0xc bytes, as far as is known
struct S_C_003D0018_6C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D0018_6C
{
    S_C_003D0018_6C_0* unk0; // 0
};

// The start of the course in which Luigi is freed: shows him in his cage and then the short time left.
// 0x74 bytes
class StartEventLuigiPrison : public StartEvent
{
public:
    StartEventLuigiPrison(const sead::SafeString& name); // 001A1314
    virtual void init(const al::ActorInitInfo& info); // 001A1120 v04
    virtual void appear(); // 001A12D0 v0C
    virtual bool isUseCinemaFrame(); // 0032DD60 v64

    DemoSceneObjHolder* mSceneObjHolder; // 60
    al::WipeSimple* mFadeUpper; // 64
    al::WipeSimple* mFadeLower; // 68
    al::LayoutActor* mTimer; // 6C
    SoundListenerChanger* mSoundListenerChanger; // 70
};

extern StartEventLuigiPrisonNrvWaitPuppet sStartEventLuigiPrisonNrvWaitPuppet;
extern StartEventLuigiPrisonNrvHurryUpAppear sStartEventLuigiPrisonNrvHurryUpAppear;
