#pragma once

#include "Types.hpp"

class PlayerActionGraph;

// Tells whether the player attacks by rolling: in the roll itself and in the jumps out of it.
// 0x8 bytes
class PlayerRollingAttackChecker
{
public:
    PlayerRollingAttackChecker(PlayerActionGraph* actionGraph); // 00198958
    virtual s32 vf00(); // 0032D7CC v00

    s32 unk4; // 4
};
