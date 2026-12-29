#pragma once

#include "Types.hpp"

class PlayerAction;

// 0x8 bytes, as far as is known
class PlayerUpperPunchChecker
{
public:
    virtual bool isUpperPunch(); // 0032DF64 v00
    void update(PlayerAction* action); // 001A4A38

    bool mIsUpperPunch; // 4
    u8 unk5[0x3];
};
