#pragma once

#include "Player/IPlayerActionFlag.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Types.hpp"

// A flag that every action in the air takes back when it ends; nothing in the game sets it.
// 0xc bytes
class PlayerActionFlag : public IPlayerActionFlag, public PlayerActionFlag_4
{
public:
    PlayerActionFlag(); // 00197F20
    virtual bool isOn(); // 0032D728 v00
    virtual void off(); // v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08

    bool mIsOn; // 8
    u8 unk9[0x3];
};
