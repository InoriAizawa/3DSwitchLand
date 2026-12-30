#pragma once

#include "Types.hpp"

class IUsePlayerGroundParts;
class PlayerCollision;
class PlayerCollisionPartsMsgSender;

// Sends a message to the collision parts that the player touches at a side.
// 0x10 bytes
class PlayerCollisionMsgSender
{
public:
    PlayerCollisionMsgSender(PlayerCollision* collision, IUsePlayerGroundParts* touchedParts, PlayerCollisionPartsMsgSender* partsMsgSender); // 001B4BD4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual bool sendToBackWall(u32 msg); // 001B4804 v04
    virtual bool sendToRightWall(u32 msg); // 001B4924 v08
    virtual bool sendToLeftWall(u32 msg); // 001B4894 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual bool sendToGroundParts(u32 msg); // 001B49B4 v18
    virtual bool sendToCeilingParts(u32 msg); // 001B4AC4 v1C
    virtual bool sendToFrontWallParts(u32 msg); // 001B4A3C v20
    virtual bool sendToWallParts(u32 msg); // 001B4B4C v24

    PlayerCollision* mCollision; // 4
    IUsePlayerGroundParts* mTouchedParts; // 8
    PlayerCollisionPartsMsgSender* mPartsMsgSender; // C
};
