#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/IUsePlayerDamage.hpp"
#include "Player/IUsePlayerHipDropLand.hpp"
#include "Player/IUsePlayerTailAttack.hpp"
#include "Player/PlayerActionBind.hpp"
#include "Types.hpp"
#include "Unsorted/IUsePlayerDamageStart.hpp"

class FootPrintController;
class PlayerActorInitInfo;
class PlayerAnimator;
class PlayerAreaChecker;
class PlayerBindJudge;
class PlayerBindPuppet;
class PlayerBindableSensorList;
class PlayerBoomerangThrower;
class PlayerCameraPosition;
class PlayerCollisionMsgSender;
class PlayerEffect;
class PlayerFigureBlinker;
class PlayerFloorTouchMsgSender;
class PlayerHipDropMsgSender;
class PlayerInput;
class PlayerInvincibleBlinker;
class PlayerInvincibleCombo;
class PlayerLookAtController;
class PlayerModelHideRequester;
class PlayerModelHolder;
class PlayerMoveEffect;
class PlayerParts;
class PlayerProperty;
class PlayerRollingAttackChecker;
class PlayerRollingCheckerHolder;
class PlayerRollingMsgSender;
class PlayerSound;
class PlayerSoundNameWithMaterial;
class PlayerStateInfo;
class PlayerStatue;
class PlayerThrowObjPool;
class PlayerTouchMsgSender;
class PlayerTrampleCombo;
class PlayerUpperPunchChecker;
class PlayerUpperPunchMsgSender;
class PlayerWaterEffect;
class PlayerWaterFlow;
class PlayerWaterHeightChecker;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace sead { class LookAtCamera; }

// Mario or Luigi. PlayerParts holds what makes the player move; the actor passes on messages, hit sensors, the camera's direction and the models.
// 0x15c bytes
class PlayerActor : public al::MapObjActor, public IUsePlayerBind, public IUsePlayerTailAttack, public IUsePlayerDamageStart, public IUsePlayerDamage, public IUsePlayerHipDropLand
{
public:
    PlayerActor(sead::LookAtCamera* camera); // 002768A4
    virtual void movement(); // 00132A58 v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00130430 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001302C4 v34
    virtual void control(); // 001326FC v4C
    virtual void updateCollider(); // 001314AC v54
    virtual void initPlayer(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo); // 00131AB4 v60
    virtual bool tryStartBind(); // v64
    virtual void clearBindableSensors(); // v68
    virtual void cancelBind(); // 0013029C v6C
    virtual void sendMsg59(); // v70
    virtual void startTailAttack(); // v74
    virtual void validateTailAttackSensor(); // v78
    virtual void invalidateTailAttackSensor(); // v7C
    virtual void sf00_68_0() {} // never called: not in the game, v80
    virtual void onDamage(); // v84
    virtual void onLastDamage(); // v88
    virtual void onHipDropLand(); // v8C
    void updatePose(); // 001310A8
    void pushFromSensor(al::HitSensor* other, al::HitSensor* self, bool isStop, f32 pushMax); // 00131304
    void createCollisionMsgSenders(); // 001314B0
    void pushOutOfSensor(al::HitSensor* other, al::HitSensor* self); // 001318BC
    void updateLookAt(); // 00175444
    void updateHitSensors(); // 0026E2C0
    bool isHipDrop(); // 00326B68
    PlayerProperty* getProperty(); // 0027DEE8
    bool startPuppet(); // 00132B94
    void endPuppet(); // 00132A28
    void checkDamageFloor(); // 001316F0
    bool isLostLookAtTarget(); // 00326A54

    PlayerParts* mParts; // 74
    PlayerInput* mInput; // 78
    PlayerAnimator* mAnimator; // 7C
    PlayerSound* mSound; // 80
    sead::LookAtCamera* mCamera; // 84
    PlayerBindableSensorList* mBindableSensorList; // 88
    al::HitSensor* mBindSensor; // 8C
    al::HitSensor* mBodySensor; // 90
    PlayerBindPuppet* mBindPuppet; // 94
    PlayerStateInfo* mStateInfo; // 98
    PlayerAreaChecker* mAreaChecker; // 9C
    PlayerWaterHeightChecker* mWaterHeightChecker; // A0
    PlayerModelHolder* mModelHolder; // A4
    PlayerModelHideRequester* mModelHideRequester; // A8
    PlayerFigureBlinker* mFigureBlinker; // AC
    PlayerInvincibleBlinker* mInvincibleBlinker; // B0
    PlayerEffect* mEffect; // B4
    sead::Vector3f mHeadSensorPosition; // B8
    sead::Vector3f mBodySensorPosition; // C4
    sead::Vector3f mFootSensorPosition; // D0
    PlayerSoundNameWithMaterial* mSoundNameWithMaterial; // DC
    PlayerThrowObjPool* mFireBallHolder; // E0
    PlayerBoomerangThrower* mBoomerang; // E4
    s32 mTailAttackFlags; // E8
    s32 mIsTailAttack; // EC
    s32 mTailAttackFrame; // F0
    PlayerCameraPosition* mCameraPosition; // F4
    PlayerBindJudge* mBindJudge; // F8
    PlayerTrampleCombo* mTrampleCombo; // FC
    PlayerInvincibleCombo* mInvincibleCombo; // 100
    PlayerWaterEffect* mWaterEffect; // 104
    PlayerWaterFlow* mWaterFlow; // 108
    PlayerStatue* mStatue; // 10C
    PlayerCollisionMsgSender* mCollisionMsgSender; // 110
    PlayerMoveEffect* mMoveEffect; // 114
    FootPrintController* mFootPrint; // 118
    FootPrintController* mFootPrintRaccoonDog; // 11C
    PlayerLookAtController* mLookAtController; // 120
    al::HitSensor* mLookAtSensor; // 124
    s32 mLookAtFrame; // 128
    sead::Vector3f mTailOffset; // 12C
    bool mIsPuppet; // 138
    bool mIsDamaged; // 139
    bool mIsValidItemGet; // 13A
    u8 unk13B[0x1];
    PlayerUpperPunchChecker* mUpperPunchChecker; // 13C
    PlayerRollingAttackChecker* mRollingChecker; // 140
    PlayerRollingCheckerHolder* unk144; // 144
    PlayerFloorTouchMsgSender* mFloorTouchMsgSender; // 148
    PlayerHipDropMsgSender* mHipDropMsgSender; // 14C
    PlayerTouchMsgSender* mTouchMsgSender; // 150
    PlayerUpperPunchMsgSender* mUpperPunchMsgSender; // 154
    PlayerRollingMsgSender* mRollingMsgSender; // 158
};
