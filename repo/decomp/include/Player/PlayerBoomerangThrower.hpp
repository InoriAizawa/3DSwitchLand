#pragma once


class PlayerBoomerang;
class PlayerProperty;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// Keeps the player's one boomerang and throws it once the last one is gone.
// 0x10 bytes
class PlayerBoomerangThrower
{
public:
    PlayerBoomerangThrower(al::LiveActor* playerModel, const al::ActorInitInfo& info, PlayerProperty* property); // 001A7FF4
    virtual bool isThrowable(); // 0032E37C v00
    virtual void startThrow(); // 00161454 v04

    PlayerBoomerang* mBoomerang; // 4
    al::LiveActor* mPlayerModel; // 8
    PlayerProperty* mProperty; // C
};
