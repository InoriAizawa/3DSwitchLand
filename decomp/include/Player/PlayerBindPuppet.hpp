#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class IUsePlayerInputFrame;
class IUsePlayerSilhouetteHide;
class PlayerAttack;
class PlayerBindEndParam;
class PlayerCollision;
class PlayerDamageJudge;
class PlayerInput;
class PlayerModelHideRequest;
class PlayerProperty;
class PlayerSound;
class PlayerWearBox;
namespace al { class HitSensor; }
namespace al { class Se; }

// The player in the hands of an object that has caught him: a pole, a door, a cannon. The object moves him and plays his actions until it ends the bind.
// 0x40 bytes
class PlayerBindPuppet
{
public:
    PlayerBindPuppet(PlayerProperty* property, PlayerSound* sound, IUsePlayerAnimator* animator, PlayerDamageJudge* damageJudge, PlayerModelHideRequest* modelHideRequest, IUsePlayerSilhouetteHide* silhouetteHolder, PlayerInput* input, PlayerCollision* collision, PlayerAttack* attack, IUsePlayerInputFrame* a10, PlayerWearBox* a11); // 0013E068
    virtual void startBind(al::HitSensor* bindSensor, al::HitSensor* playerSensor); // 0013E03C v00
    virtual void endBind(); // 0013DFA0 v04
    virtual void setTrans(const sead::Vector3f& trans); // 0013E048 v08
    virtual void setVelocity(const sead::Vector3f& velocity); // 0013DE5C v0C
    virtual void setFront(const sead::Vector3f& front); // 0027DCD0 v10
    virtual void setUp(const sead::Vector3f& up); // 0027DCB4 v14
    virtual sead::Vector3f& getTrans(); // 00327578 v18
    virtual sead::Vector3f& getVelocity(); // 00327504 v1C
    virtual sead::Vector3f& getFront(); // 003274F8 v20
    virtual sead::Vector3f& getUp(); // 00327580 v24
    virtual PlayerInput* getInput(); // 00327570 v28
    virtual PlayerCollision* getCollision(); // 003274F0 v2C
    virtual IUsePlayerInputFrame* getInputTriggerResetter(); // 0013DEB0 v30
    virtual void validateAttack(); // 0013DF74 v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual void startUpperPunchTimer(s32 frameNum); // 002CF6FC v3C
    virtual void validateItemGet(); // 002691CC v40
    virtual void invalidateItemGet(); // 002CF0F8 v44
    virtual void startAction(const sead::SafeString& actionName); // 00327520 v48
    virtual void setAnimRate(f32 rate); // 00327530 v4C
    virtual bool isActionEnd(); // 00327510 v50
    virtual bool isActionPlaying(const sead::SafeString& actionName); // 0032758C v54
    virtual f32 getAnimFrameMax(); // 00327550 v58
    virtual f32 getAnimFrame(); // 00327540 v5C
    virtual al::Se* startSe(const sead::SafeString& name); // 00327560 v60
    virtual void damage(); // 0018F994 v64
    virtual void updateTouchDamageFloor(); // 0013DEB8 v68
    virtual void hideModel(); // 0013E01C v6C
    virtual void showModel(); // 0013E02C v70
    virtual s32 vf74() { return 0; } // never called: not in the game, v74
    virtual void hideSilhouette(); // 0013DE7C v78
    virtual void showSilhouette(); // 0013DE8C v7C
    virtual void requestBindEndNormal(); // 0013DF84 v80
    virtual void requestBindEndSquat(); // 0013DEA4 v84
    virtual void setBindEndParam(PlayerBindEndParam* param); // 0013DE9C v88
    virtual void enableWearBox(); // 0013DF90 v8C

    PlayerProperty* mProperty; // 4
    PlayerSound* mSound; // 8
    IUsePlayerAnimator* mAnimator; // C
    al::HitSensor* mBindSensor; // 10
    al::HitSensor* mPlayerSensor; // 14
    PlayerDamageJudge* mDamageJudge; // 18
    PlayerModelHideRequest* mModelHideRequest; // 1C
    IUsePlayerSilhouetteHide* mSilhouetteHolder; // 20
    PlayerInput* mInput; // 24
    PlayerCollision* mCollision; // 28
    PlayerAttack* mAttack; // 2C
    PlayerBindEndParam* mBindEndParam; // 30
    bool mIsBindEndNormal; // 34
    bool mIsBindEndSquat; // 35
    bool mIsTouchDamageFloor; // 36
    u8 unk37[0x1];
    IUsePlayerInputFrame* mInputTriggerResetter; // 38
    PlayerWearBox* mWearBox; // 3C
};
