#pragma once

#include "Types.hpp"

class PlayerFireBallCreator;
class PlayerFireBall_60;

// A number of things that the player can throw, such as the two fire balls; the first that is free is thrown.
// 0xc bytes
class PlayerThrowObjPool
{
public:
    PlayerThrowObjPool(s32 objNum, PlayerFireBallCreator* creator); // 001A49D0
    virtual bool isEnableThrow(); // 0032DF10 v00
    virtual void throwObj(); // 001A4968 v04

    s32 mObjNum; // 4
    PlayerFireBall_60** mObjs; // 8
};
