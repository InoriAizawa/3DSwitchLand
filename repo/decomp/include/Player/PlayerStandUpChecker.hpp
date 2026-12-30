#pragma once

#include "Types.hpp"

class PlayerFigureStatus;
class PlayerProperty;
class PlayerSphereMoveChecker;

// Whether there is room above a squatting player to stand up; mini Mario always has it.
// 0x14 bytes
class PlayerStandUpChecker
{
public:
    PlayerStandUpChecker(PlayerSphereMoveChecker* spaceChecker, PlayerProperty* property, PlayerFigureStatus* figureStatus); // 0018A4D8
    virtual bool isEnableStandUp(); // 0032C3A0 v00
    void update(); // 0018A3BC

    PlayerSphereMoveChecker* mSpaceChecker; // 4
    PlayerProperty* mProperty; // 8
    PlayerFigureStatus* mFigureStatus; // C
    bool mIsExistSpace; // 10
    u8 unk11[0x3];
};
