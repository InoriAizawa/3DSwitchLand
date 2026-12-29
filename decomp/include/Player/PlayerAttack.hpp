#pragma once


class IPlayerThrower;
class IUsePlayerTailAttack;
class PlayerAnimator;
class PlayerBoomerangAttack;
class PlayerCollision;
class PlayerEffect;
class PlayerFigureStatus;
class PlayerFireBallAttack;
class PlayerInput;
class PlayerStandUpChecker;
class PlayerTailAttack;
class PlayerWearBox;

// The attacks of the figures: fire balls, the boomerang and the tail. Nothing is thrown under a box, and other actions can stop an attack early.
// 0x1c bytes
class PlayerAttack
{
public:
    PlayerAttack(PlayerInput* input, PlayerAnimator* animator, PlayerEffect* effect, PlayerFigureStatus* figureStatus, IPlayerThrower* fireBallThrower, IPlayerThrower* boomerangThrower, IUsePlayerTailAttack* tailAttackSensor, PlayerStandUpChecker* standUpChecker, PlayerWearBox* wearBox, PlayerCollision* collision); // 00162930
    virtual void validate(); // 00162924 v00
    virtual void invalidate(); // 0016278C v04
    virtual void setCancelThrowEarly(bool isCancelEarly); // 00162798 v08
    virtual void setThrowNextAnim(const char* animName); // 00162A34 v0C
    virtual void setTailAttackNextAnim(const char* animName); // 00175900 v10
    virtual bool isAttacking(); // 00328E14 v14
    virtual void cancel(); // 00175BA8 v18
    void update(); // 001627AC

    PlayerAnimator* mAnimator; // 4
    PlayerFireBallAttack* mFireBallAttack; // 8
    PlayerBoomerangAttack* mBoomerangAttack; // C
    PlayerTailAttack* mTailAttack; // 10
    bool mIsValid; // 14
    bool mIsNotWearBox; // 15
    bool mIsValidThrow; // 16
    bool mIsValidTailAttack; // 17
    PlayerWearBox* mWearBox; // 18
};
