#pragma once

#include "Player/IPlayerHipDropMsgSender.hpp"
#include "Player/PlayerHipDropMsgSender_4.hpp"
#include "Types.hpp"

class PlayerCollisionMsgSender;
class PlayerHipDropMsgSender;
class PlayerStateInfo;
struct S_001B7F6C_0;

// 0x1c bytes, as far as is known
struct S_001B7F6C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x10 bytes
class PlayerHipDropMsgSender : public IPlayerHipDropMsgSender, public PlayerHipDropMsgSender_4
{
public:
    PlayerHipDropMsgSender(PlayerStateInfo* stateInfo); // 001B7FDC
    virtual bool send(PlayerCollisionMsgSender* sender); // 001B7F6C v00
    virtual void onLand(); // 001B7FD0 v04

    bool mIsLanded; // 8
    u8 unk9[0x3];
    PlayerStateInfo* mStateInfo; // C
};
