#pragma once

#include "Player/PlayerFigure.hpp"
#include "Types.hpp"

class PlayerFigureStatus;
class PlayerModelHolder;

// Shows the old and the new model in turn while the figure changes.
// 0x18 bytes
class PlayerFigureBlinker
{
public:
    PlayerFigureBlinker(PlayerFigureStatus* figureStatus, PlayerModelHolder* modelHolder); // 0018A538
    virtual bool isBlink(); // 0032C3B8 v00
    void update(); // 0026E1E8
    void init(); // 0018A500

    PlayerFigureStatus* mFigureStatus; // 4
    PlayerModelHolder* mModelHolder; // 8
    PlayerFigure mShownFigure; // C
    PlayerFigure mFigure; // 10
    s32 mBlinkFrame; // 14
};
