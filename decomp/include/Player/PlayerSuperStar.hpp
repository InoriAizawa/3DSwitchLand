#pragma once

#include "Types.hpp"

class PlayerAnimator;
class PlayerDamageInvalidTimer;
class PlayerEffect;
class PlayerFigureStatus;
class PlayerSound;

// The time in which the player is invincible after touching a super star.
// 0x20 bytes
class PlayerSuperStar
{
public:
    PlayerSuperStar(PlayerAnimator* animator, PlayerEffect* effect, PlayerSound* sound, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerFigureStatus* figureStatus); // 0019F950
    virtual bool isActive(); // 0032DD1C v00
    void update(); // 0019F674
    void start(); // 0019F844

    PlayerAnimator* mAnimator; // 4
    PlayerEffect* mEffect; // 8
    PlayerSound* mSound; // C
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // 10
    PlayerFigureStatus* mFigureStatus; // 14
    bool mIsPlayingBgm; // 18
    bool mIsActive; // 19
    bool mIsEnding; // 1A
    u8 unk1B[0x1];
    s32 mRestFrame; // 1C
};
