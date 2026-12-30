#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerActionGraph;
class PlayerCollision;
class PlayerProperty;

// Whether the player has fallen far, counted from where the ground was left; some actions start it anew.
// 0x20 bytes
class PlayerFallDistance
{
public:
    PlayerFallDistance(); // 001901F8
    virtual bool isFar(); // 0032C7C4 v00
    virtual void reset(); // 0018FDA0 v04
    void init(PlayerProperty* property, PlayerActionGraph* actionGraph, PlayerCollision* collision); // 0018FDB0
    void update(); // 0018FDBC

    bool mIsFarFall; // 4
    bool mIsFalling; // 5
    u8 unk6[0x2];
    sead::Vector3f mStartPosition; // 8
    PlayerProperty* mProperty; // 14
    PlayerActionGraph* mActionGraph; // 18
    PlayerCollision* mCollision; // 1C
};
