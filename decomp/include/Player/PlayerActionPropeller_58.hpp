#pragma once

#include "Player/PlayerActionConditionActionCancelMove.hpp"

// 0x4 bytes, as far as is known
class PlayerActionPropeller_58 : public IUsePlayerActionCancel
{
public:
    virtual bool isEnableCancel() = 0; // v00

};
