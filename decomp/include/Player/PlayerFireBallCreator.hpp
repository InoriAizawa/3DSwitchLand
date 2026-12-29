#pragma once


class PlayerProperty;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x10 bytes
class PlayerFireBallCreator
{
public:
    PlayerFireBallCreator(PlayerProperty* property, al::LiveActor* playerModel, al::ActorInitInfo* info); // 0019F65C
    virtual void* create(); // 0019F5F0 v00

    PlayerProperty* mProperty; // 4
    al::LiveActor* mPlayerModel; // 8
    al::ActorInitInfo* mInitInfo; // C
};
