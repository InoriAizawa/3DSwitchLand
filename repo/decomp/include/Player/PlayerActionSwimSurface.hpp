#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionSwimSurface;
class PlayerBodyTilt;
class PlayerFigureStatus;
class PlayerWaterFlow;
class PlayerWaterHeightChecker;
struct S_C_003D13A8_18;

// 0x4 bytes, as far as is known
struct S_C_003D13A8_18
{
    u8 unk0[0x4];
};

// Treading water near the surface, which the player is drawn to when the button isn't used for a while.
// 0x1c bytes, as far as is known
class PlayerActionSwimSurface : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSwimSurface, PlayerAction);
    PlayerActionSwimSurface(PlayerActionParts* parts, PlayerFigureStatus* figureStatus, PlayerWaterFlow* waterFlow, PlayerWaterHeightChecker* waterHeightChecker, PlayerBodyTilt* bodyTilt); // 001BA528
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 001BA12C v0C
    virtual void move(); // 001BA270 v10
    virtual void setup(); // 001BA13C v14
    virtual void end(); // 001BA4F8 v18
    void updateAnim(); // 001BA008

    PlayerActionParts* mParts; // 4
    PlayerFigureStatus* mFigureStatus; // 8
    PlayerWaterFlow* mWaterFlow; // C
    PlayerWaterHeightChecker* mWaterHeightChecker; // 10
    PlayerBodyTilt* mBodyTilt; // 14
    s32 mNoPaddleFrame; // 18
};
