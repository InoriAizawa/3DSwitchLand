#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerFrontWall;
class PlayerActionConditionWallSlide;
class PlayerArrowChecker;
class PlayerGroundHeightChecker;
class PlayerProperty;
class PlayerWallTouchInfo;

// 0x4 bytes, as far as is known
class IUsePlayerFrontWall
{
public:
    virtual bool isExistFrontWall() = 0; // v00
    virtual sead::Vector3f& getFrontWallNormal() = 0; // v04

};

// Whether the falling player can slide down the wall in front; the wall jumped off last is only met again further down.
// 0x18 bytes, as far as is known
class PlayerActionConditionWallSlide : public PlayerActionCondition
{
public:
    PlayerActionConditionWallSlide(IUsePlayerFrontWall* frontWall, PlayerProperty* property, PlayerArrowChecker* arrowChecker, PlayerWallTouchInfo* wallTouchInfo, PlayerGroundHeightChecker* groundHeightChecker); // 002D3014
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2D44 v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerFrontWall* mFrontWall; // 4
    PlayerProperty* mProperty; // 8
    PlayerArrowChecker* mArrowChecker; // C
    PlayerWallTouchInfo* mWallTouchInfo; // 10
    PlayerGroundHeightChecker* mGroundHeightChecker; // 14
};

namespace rp { bool checkPlayerWallInDir(PlayerProperty* property, PlayerArrowChecker* arrowChecker, const sead::Vector3f& dir); } // 0018F51C
