#pragma once

#include "Layout/GameCountUp.hpp"
#include "Types.hpp"

// 0x40 bytes, as far as is known
class GameCountUpCoin : public GameCountUp
{
public:
    GameCountUpCoin();
    virtual void setCount(s32 count); // 00159FA4 v2C
    virtual f32 getOffsetZ(); // 00328838 v30

};
