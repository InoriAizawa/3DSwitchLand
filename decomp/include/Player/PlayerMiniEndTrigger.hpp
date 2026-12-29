#pragma once

#include "Player/PlayerFigure.hpp"
#include "Types.hpp"

class PlayerFigureStatus;

// Tells for one frame that the player is no longer small.
// 0x10 bytes
class PlayerMiniEndTrigger
{
public:
    PlayerMiniEndTrigger(PlayerFigureStatus* figureStatus); // 00182E98
    virtual bool isMiniEnd(); // 0032B700 v00
    void update(); // 00182E50

    PlayerFigureStatus* mFigureStatus; // 4
    PlayerFigure mFigure; // 8
    bool mIsMiniEnd; // C
    u8 unkD[0x3];
};
