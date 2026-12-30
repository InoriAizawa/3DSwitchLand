#pragma once

#include "Demo/StartEvent.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DualWipe;
class StartEventDoorNrvStandBy;
class StartEventDoorNrvStart;
namespace al { class ActorInitInfo; }

// The start of a course through a door, a pipe or Peepa's house: a sound, then the wipe opens.
// 0x6c bytes
class StartEventDoor : public StartEvent
{
public:
    StartEventDoor(const sead::SafeString& name); // 00166C98
    virtual void init(const al::ActorInitInfo& info); // 00166AFC v04
    virtual void appear(); // 00166C70 v0C
    virtual s32 getWipeOpenStep(); // 00329488 v60

    DualWipe* mWipe; // 60
    s32 mOpenStep; // 64
    s32 unk68; // 68
};

extern StartEventDoorNrvStandBy sStartEventDoorNrvStandBy;
extern StartEventDoorNrvStart sStartEventDoorNrvStart;
