#pragma once

#include "Types.hpp"

class PlayerCollisionMsgSender;
class PlayerFloorTouchMsgSender;
struct S_001BA560_0;

// 0x1c bytes, as far as is known
struct S_001BA560_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes
class PlayerFloorTouchMsgSender
{
public:
    PlayerFloorTouchMsgSender(); // 001BA5A4
    virtual bool send(PlayerCollisionMsgSender* sender); // 001BA560 v00

};
