#pragma once

#include "Player/PlayerFigure.hpp"

// 0x4 bytes, as far as is known
class IPlayerModelHolder
{
public:
    virtual void changeFigure(const PlayerFigure& figure) = 0; // v00

};
