#pragma once

#include "Types.hpp"

class PlayerCollision;
class PlayerCollisionMsgSender;
class PlayerRollingAttackChecker;
class PlayerRollingMsgSender;
class PlayerTrigger;
struct S_001B8000_0;

// 0x28 bytes, as far as is known
struct S_001B8000_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x14 bytes
class PlayerRollingMsgSender
{
public:
    PlayerRollingMsgSender(PlayerRollingAttackChecker* rollingChecker, PlayerCollision* collision, PlayerTrigger* trigger); // 001B80BC
    virtual bool send(PlayerCollisionMsgSender* sender); // 001B8000 v00

    PlayerRollingAttackChecker* mRollingChecker; // 4
    PlayerCollision* mCollision; // 8
    PlayerTrigger* mTrigger; // C
    bool mIsAccepted8; // 10
    bool mIsAccepted9; // 11
    u8 unk12[0x2];
};
