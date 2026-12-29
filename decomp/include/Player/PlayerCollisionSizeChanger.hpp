#pragma once

#include "Types.hpp"

class PlayerCollision;

// 0xc bytes
class PlayerCollisionSizeChanger
{
public:
    PlayerCollisionSizeChanger(PlayerCollision* collision); // 0018F974
    virtual void changeSmall(); // 0018F8F4 v00
    virtual void changeNormal(); // 0018F90C v04
    virtual void startSquat(); // 0018F934 v08
    virtual void endSquat(); // 0018F94C v0C
    virtual bool isSmall(); // 0032C780 v10

    PlayerCollision* mCollision; // 4
    bool mIsSmall; // 8
    bool mIsSquat; // 9
    u8 unkA[0x2];
};
