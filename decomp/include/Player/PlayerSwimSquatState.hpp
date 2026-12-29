#pragma once

#include "Player/PlayerSwimSquatStateType.hpp"
#include "Types.hpp"

// 0x8 bytes, as far as is known
class PlayerSwimSquatState
{
public:
    PlayerSwimSquatStateType mType; // 0
    bool mIsChanged; // 4
    u8 unk5[0x3];
};
