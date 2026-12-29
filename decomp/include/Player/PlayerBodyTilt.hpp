#pragma once

#include "Types.hpp"

class PlayerFigureStatus;
class PlayerProperty;
class PlayerWaterFlow;

// Leans the swimming player's model forward, the more the faster the player is.
// 0x18 bytes
class PlayerBodyTilt
{
public:
    PlayerBodyTilt(PlayerProperty* property, PlayerWaterFlow* waterFlow, PlayerFigureStatus* figureStatus); // 001822E8
    virtual void end(); // 00182268 v00
    virtual void start(); // 00182250 v04
    virtual void reset(); // 0018225C v08
    virtual void keepUpright(); // 00182244 v0C
    virtual bool isTilted(); // 0032B6C8 v10
    void update(); // 00182274
    void updateTilt(); // 0018206C

    PlayerProperty* mProperty; // 4
    PlayerWaterFlow* mWaterFlow; // 8
    PlayerFigureStatus* mFigureStatus; // C
    f32 mAngle; // 10
    bool mIsActive; // 14
    bool mIsRequested; // 15
    bool mIsReset; // 16
    bool mIsUpright; // 17
};
