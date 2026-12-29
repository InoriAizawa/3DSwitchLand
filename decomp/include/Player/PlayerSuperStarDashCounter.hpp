#pragma once

#include "Types.hpp"

class PlayerActionGraph;
class PlayerInput;
class PlayerProperty;
class PlayerSuperStar;

// 0x18 bytes
class PlayerSuperStarDashCounter
{
public:
    PlayerSuperStarDashCounter(); // 00198800
    virtual f32 getDashRate(); // 0032D770 v00
    virtual bool isDashFrameMax(); // 0032D744 v04
    void init(PlayerActionGraph* actionGraph, PlayerSuperStar* superStar, PlayerInput* input, PlayerProperty* property); // 00198558
    void update(); // 00198568

    u32 mFrame; // 4
    PlayerActionGraph* mActionGraph; // 8
    PlayerSuperStar* mSuperStar; // C
    PlayerInput* mInput; // 10
    PlayerProperty* mProperty; // 14
};
