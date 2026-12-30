#pragma once

#include "Types.hpp"

class PlayerCollisionMsgSender;
class PlayerFigureStatus;
class PlayerSuperStar;
class PlayerTouchMsgSender;
struct S_001A8048_0;

// 0x24 bytes, as far as is known
struct S_001A8048_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x8];
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
};

// Tells everything at the player's sides that it is touched, and first that the player is invincible.
// 0xc bytes
class PlayerTouchMsgSender
{
public:
    PlayerTouchMsgSender(PlayerSuperStar* superStar, PlayerFigureStatus* figureStatus); // 001A81A4
    virtual bool send(PlayerCollisionMsgSender* sender); // 001A8048 v00

    PlayerSuperStar* mSuperStar; // 4
    PlayerFigureStatus* mFigureStatus; // 8
};
