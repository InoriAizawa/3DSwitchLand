#pragma once

#include "Demo/StartEvent.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DualWipe;
struct S_C_003CDBCC_64;
struct S_C_003CDBCC_64_0;
class StartEventHurryUp;
class StartEventHurryUpNrvAppear;
class StartEventHurryUpNrvEnd;
class StartEventHurryUpNrvStandBy;
class StartEventHurryUpNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class LayoutActor; }

// 0xc bytes, as far as is known
struct S_C_003CDBCC_64_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003CDBCC_64
{
    S_C_003CDBCC_64_0* unk0; // 0
};

// The start of a course with little time: shows the timer before the player may move.
// 0x68 bytes
class StartEventHurryUp : public StartEvent
{
public:
    StartEventHurryUp(const sead::SafeString& name); // 0018533C
    virtual void init(const al::ActorInitInfo& info); // 001851FC v04
    virtual void appear(); // 00185314 v0C

    DualWipe* mFade; // 60
    al::LayoutActor* mTimer; // 64
};

extern StartEventHurryUpNrvStandBy sStartEventHurryUpNrvStandBy;
extern StartEventHurryUpNrvAppear sStartEventHurryUpNrvAppear;
extern StartEventHurryUpNrvWait sStartEventHurryUpNrvWait;
extern StartEventHurryUpNrvEnd sStartEventHurryUpNrvEnd;
