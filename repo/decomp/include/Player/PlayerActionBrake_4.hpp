#pragma once

#include "Player/PlayerActionConditionActionEndFall.hpp"

// 0x4 bytes, as far as is known
class PlayerActionBrake_4 : public IUsePlayerActionEnd
{
public:
    virtual bool isEnd() = 0; // v00

};
