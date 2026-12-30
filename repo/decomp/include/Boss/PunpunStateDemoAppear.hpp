#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class PlayerPuppet;
class Punpun;
class PunpunStateDemoAppearNrvDemo;
class PunpunStateDemoAppearNrvWaitPuppet;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class LiveActor; }

// Pom Pom's entrance: comes out of the boomerang's demo while the player stands as a puppet.
// 0x20 bytes
class PunpunStateDemoAppear : public al::NerveStateBase
{
public:
    PunpunStateDemoAppear(Punpun* punpun, al::ActorInitInfo* info, al::CameraTicket* camera, al::LiveActor* boomerang, bool isPutPlayerOnGround); // 001A043C
    virtual void appear(); // 001A0314 v10
    bool tryPutPlayerOnGround(); // 001A021C

    al::LiveActor* mPunpun; // C
    PlayerPuppet* mPlayerPuppet; // 10
    al::CameraTicket* mCamera; // 14
    al::LiveActor* mBoomerang; // 18
    bool mIsPutPlayerOnGround; // 1C
    u8 unk1D[0x3];
};

extern PunpunStateDemoAppearNrvWaitPuppet sPunpunStateDemoAppearNrvWaitPuppet;
extern PunpunStateDemoAppearNrvDemo sPunpunStateDemoAppearNrvDemo;
