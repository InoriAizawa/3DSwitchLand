#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Bunbun;
class BunbunAndPunpunTagObjNrvDemo;
class PlayerPuppet;
class Punpun;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }

// The battle against Boom Boom and Pom Pom together: their entry, the music and what happens when one of them is beaten.
// 0x74 bytes
class BunbunAndPunpunTagObj : public al::MapObjActor
{
public:
    BunbunAndPunpunTagObj(const sead::SafeString& name); // 0019A0DC
    virtual void init(const al::ActorInitInfo& info); // 00199F50 v04
    virtual void kill(); // 0019A0B4 v14
    void updateBattle(); // 00212954
    void exeDemoAppear(); // 00199E04

    PlayerPuppet* mPuppet; // 60
    al::CameraTicket* mCamera; // 64
    Bunbun* mBunbun; // 68
    Punpun* mPunpun; // 6C
    bool mIsBgmStopped; // 70
    u8 unk71[0x3];
};

extern BunbunAndPunpunTagObjNrvDemo sBunbunAndPunpunTagObjNrvDemo;
