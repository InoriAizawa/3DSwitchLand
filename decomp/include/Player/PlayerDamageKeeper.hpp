#pragma once

#include "Types.hpp"

class PlayerDamageInvalidTimer;
class PlayerFigureStatus;
class PlayerSound;

// Takes a figure from the player when hurt and remembers whether that was the last one.
// 0x14 bytes
class PlayerDamageKeeper
{
public:
    PlayerDamageKeeper(PlayerFigureStatus* figureStatus, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerSound* sound); // 00182488
    virtual void damage(); // 00182358 v00
    virtual void startInvalid(); // 00182328 v04
    virtual bool isLastDamage(); // 0032B6E8 v08

    PlayerFigureStatus* mFigureStatus; // 4
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // 8
    PlayerSound* mSound; // C
    bool mIsLastDamage; // 10
    u8 unk11[0x3];
};
