#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// 0x14 bytes
class al::LiveActorGroup
{
public:
    LiveActorGroup(const char* name, s32 maxActorNum); // 00277D98
    virtual void registerActor(al::LiveActor* a1); // 001CAB0C v00
    void makeActorDeadAll(); // 001CAB24
    void killAll(); // 00259320
    al::LiveActor* getDeadActor(); // 0025F29C

    const char* mName; // 4
    s32 mMaxActorNum; // 8
    s32 mActorNum; // C
    al::LiveActor** mActors; // 10
};
