#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
class PlayerPuppet;
namespace al { class ActorInitInfo; }

// Plays the demo of its own name when its switch comes on, and has the player hidden meanwhile.
// 0x6c bytes
class DemoStarter : public al::MapObjActor
{
public:
    DemoStarter(const sead::SafeString& a1); // 00255D94
    virtual void init(const al::ActorInitInfo& info); // 0012BBDC v04
    virtual void appear(); // 0012BD64 v0C

    DemoSceneObjHolder* mDemoObjHolder; // 60
    PlayerPuppet* mPuppet; // 64
    bool mIsKoopaDown; // 68
    bool mIsStopTimeLimit; // 69
    u8 unk6A[0x2];
};
