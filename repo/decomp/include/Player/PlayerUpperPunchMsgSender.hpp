#pragma once

#include "Types.hpp"

class PlayerActionGraph;
class PlayerCollision;
class PlayerCollisionMsgSender;
class PlayerProperty;
class PlayerTrigger;
class PlayerUpperPunchChecker;
class PlayerUpperPunchMsgSender;
struct S_001BA5B4_0;

// 0x20 bytes, as far as is known
struct S_001BA5B4_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x18 bytes
class PlayerUpperPunchMsgSender
{
public:
    PlayerUpperPunchMsgSender(PlayerProperty* property, PlayerUpperPunchChecker* upperPunchChecker, PlayerCollision* collision, PlayerActionGraph* actionGraph, PlayerTrigger* trigger); // 001BA67C
    virtual s32 vf00(PlayerCollisionMsgSender* a1); // 001BA5B4 v00
    bool isUpperPunchAction(); // 0032EFD4

    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};
