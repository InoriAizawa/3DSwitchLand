#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerMoveAnim.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FootPrintAction;
class FootPrintController;
class IUsePlayerBind;
class IUsePlayerDamage;
class IUsePlayerHipDropLand;
class IUsePlayerInputFrame;
class IUsePlayerModelHide;
class IUsePlayerTailAttack;
class PlayerAction;
class PlayerActionBind_8;
class PlayerActionFlag;
class PlayerActionFlag_4;
class PlayerActionGraph;
class PlayerActionGraphBuilder;
class PlayerActionMove_4;
class PlayerActionNode;
class PlayerActionPropeller_5C;
class PlayerActionResetter;
class PlayerActor;
class PlayerActorInitInfo;
class PlayerAfterMoveUpdater;
class PlayerAnimArchiveNames;
class PlayerAnimFrameCtrl;
class PlayerAnimator;
class PlayerArchiveNames;
class PlayerAreaChecker;
class PlayerArrowChecker;
class PlayerAttack;
class PlayerBindFrameCounter;
class PlayerBindPuppetInfo;
class PlayerBinder;
class PlayerBodyTilt;
class PlayerCameraPosition;
class PlayerCeilingHitCounter;
class PlayerCollision;
class PlayerCollisionHit;
class PlayerCollisionHitIterator;
class PlayerCollisionPartsMtxGetter;
class PlayerCollisionSizeChanger;
class PlayerConst;
class PlayerConstHolder;
class PlayerCountdown;
class PlayerDamageInvalidTimer;
class PlayerDamageJudge;
class PlayerDamageKeeper;
class PlayerDeadStarter;
class PlayerEffect;
class PlayerFallDistance;
class PlayerFallSlowlyState;
class PlayerFigureBlinker;
class PlayerFigureStatus;
class PlayerGroundHeightChecker;
class PlayerGroundSpeedAverage;
class PlayerHitSensorParams;
class PlayerInput;
class PlayerInvincibleBlinker;
class PlayerJumpCounter;
class PlayerJumpHeight;
class PlayerLandListenerHolder;
class PlayerLandListenerList;
class PlayerLandTrigger;
class PlayerLookAtController;
class PlayerMiniEndTrigger;
class PlayerModel;
class PlayerModelHideRequest;
class PlayerModelHideRequester;
class PlayerModelHolder;
class PlayerMoveDistance;
class PlayerMoveEffect;
class PlayerParts;
class PlayerPropellerFlownFlag;
class PlayerProperty;
class PlayerSound;
class PlayerSoundReplacer;
class PlayerSphereChecker;
class PlayerSphereMoveChecker;
class PlayerStandUpChecker;
class PlayerStateInfo;
class PlayerStatue;
class PlayerSuperStar;
class PlayerSuperStarDashCounter;
class PlayerTrigger;
class PlayerUpperPunchTimer;
class PlayerVerticalLimitSkipFlag;
class PlayerWallTouchInfo;
class PlayerWaterEffect;
class PlayerWaterFlow;
class PlayerWaterHeightChecker;
class PlayerWearBox;
struct S_001316F0_148;
struct S_001316F0_14C;
struct S_001316F0_150;
struct S_001316F0_154;
struct S_001316F0_158;
struct S_001316F0_74;
struct S_001316F0_74_14;
struct S_001316F0_74_14_0;
struct S_001316F0_98;
struct S_001316F0_98_0;
struct S_001316F0_A4;
struct S_00132A28_74;
struct S_00132A28_78;
struct S_00132A28_78_0;
struct S_00132D0C_0;
struct S_00132D0C_4;
struct S_00132D0C_8;
struct S_00132D0C_8_0;
struct S_001332D4;
struct S_00143780;
struct S_0015B7AC_;
struct S_0015B7AC_10;
struct S_0015B7AC_10_0;
struct S_0015B7AC_10_0_C;
struct S_0015B7AC_1C;
struct S_00173604_0_4_0;
struct S_00173604_0_C;
struct S_00173604_0_C_8;
struct S_00173604_0_C_8_10;
struct S_00173604_0_C_8_10_0;
struct S_001814A4_EC;
struct S_00181D98_0;
struct S_00181D98_0_0;
struct S_00181F08_10;
struct S_00181F08_14;
struct S_00181F08_14_0;
struct S_00181F08_18;
struct S_00181F08_C;
struct S_00181F08_C_0;
struct S_0018201C_10;
struct S_0018201C_10_0;
struct S_0018201C_14;
struct S_0018201C_4;
struct S_0018201C_4_0;
struct S_0018201C_8;
struct S_0018201C_8_0;
struct S_0018201C_C;
struct S_0018201C_C_0;
struct S_0018201C__0;
struct S_0018201C__8;
struct S_0018201C__8_0;
struct S_0018201C__8_0_4;
struct S_0018201C___4;
struct S_0018201C___8;
struct S_00182038_4;
struct S_00182E50_4;
struct S_0018B620;
struct S_0018B620_4;
struct S_0018B620_4_8;
struct S_0018B620_8;
struct S_0018B620_8_8;
struct S_0018FA50_10;
struct S_0018FA50_14;
struct S_0018FA50_18;
struct S_0018FA50_18_0;
struct S_0018FA50_8;
struct S_0018FA50_8_0;
struct S_0018FA50_C;
struct S_0018FA50_C_0;
struct S_0018FB84_4;
struct S_001955A8;
struct S_00197F3C_4;
struct S_00198558_10;
struct S_00198558_10_0;
struct S_00198558_14;
struct S_00198558_C;
struct S_00198828_0;
struct S_00198828_0_0;
struct S_0019FB38_8;
struct S_0019FC00_;
struct S_001A81BC_0;
struct S_001B80EC_;
struct S_001B80EC_24;
struct S_001B80EC_24_0;
struct S_001B80EC_C;
struct S_001B80EC__0;
struct S_001B8A60_0;
struct S_001B8A60_8;
struct S_001BF6E8_28;
struct S_001BF6E8_28_0;
struct S_001DEA24_28;
struct S_001DEA24_28_0;
struct S_001E5780_28;
struct S_001E5780_28_0;
struct S_001E726C_28;
struct S_001E726C_28_0;
struct S_001E79E8_28;
struct S_001E79E8_28_0;
struct S_001E881C_28;
struct S_001E881C_28_0;
struct S_001E95C8_28;
struct S_001E95C8_28_0;
struct S_00251D58;
struct S_0026E978_28;
struct S_0026E978_28_0;
struct S_0026E994_28;
struct S_0026E994_28_0;
struct S_0026E9B0;
struct S_0026E9B0_28;
struct S_0026E9B0_28_0;
struct S_0026E9CC_28;
struct S_0026E9CC_28_0;
struct S_0026EA88;
struct S_0026EA88_28;
struct S_0026EA88_28_0;
struct S_0026EBE0;
struct S_002768A4;
struct S_00309334;
struct S_00326A54_124;
struct S_00326A54_124_28;
struct S_00326A54_98;
struct S_00326A54_98_0;
struct S_00326B68_7C;
struct S_00326B68_7C_0;
struct S_0036BC24;
struct S_0036BC24_;
struct S_C_003C6828_94;
namespace al { class ActorInitInfo; }
namespace al { class AreaObj; }
namespace al { class ByamlIter; }
namespace al { class EffectObj; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class Triangle; }

// Everything that makes up the player besides its actor: properties, input, collision, action graph and the judges that are updated each frame.
// 0xf8 bytes, as far as is known
class PlayerParts
{
public:
    PlayerParts(PlayerInput* input, IUsePlayerInputFrame* inputTriggerResetter, PlayerAnimator* animator, PlayerEffect* effect, PlayerSound* sound, IUsePlayerBind* bindable, PlayerAreaChecker* areaChecker, PlayerSphereChecker* a8, PlayerSphereMoveChecker* spaceChecker, PlayerArrowChecker* a10, void* fireBallShooter, void* boomerangShooter, IUsePlayerTailAttack* tailAttack, PlayerCameraPosition* cameraPosition, PlayerBindPuppetInfo* bindPuppetInfo, PlayerCollisionPartsMtxGetter* a16, PlayerWaterFlow* waterFlow, void* a18, PlayerWaterHeightChecker* waterHeightChecker, PlayerStatue* statue, IUsePlayerHipDropLand* a21); // 00309334
    void init(); // 001814A4
    void updateSound(); // 00308A68
    void updateEffect(); // 00308C64
    void hitCeiling(f32 fallSpeed); // 00308E84
    void setDamageListener(IUsePlayerDamage* listener); // 00308FB4
    void updateCollisionSize(); // 00308FD0
    void update(); // 00309008
    PlayerActionFlag_4* getActionFlag(); // 00308FC0

    PlayerProperty* mProperty; // 0
    PlayerSphereChecker* unk4; // 4
    PlayerArrowChecker* unk8; // 8
    PlayerInput* mInput; // C
    IUsePlayerInputFrame* mInputTriggerResetter; // 10
    PlayerCollision* mCollision; // 14
    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 18
    PlayerAnimator* mAnimator; // 1C
    PlayerTrigger* mTrigger; // 20
    PlayerSound* mSound; // 24
    PlayerBinder* mBinder; // 28
    PlayerBindFrameCounter* mBindFrameCounter; // 2C
    PlayerAreaChecker* mAreaChecker; // 30
    PlayerGroundHeightChecker* mGroundHeightChecker; // 34
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // 38
    bool mIsRollingAttackAccepted; // 3C
    u8 unk3D[0x3];
    PlayerFigureStatus* mFigureStatus; // 40
    PlayerDeadStarter* mDeadStarter; // 44
    PlayerActionGraph* mActionGraph; // 48
    IUsePlayerBind* mBindable; // 4C
    PlayerDamageKeeper* mDamageKeeper; // 50
    PlayerSuperStar* mSuperStar; // 54
    PlayerAttack* mAttack; // 58
    PlayerCameraPosition* mCameraPosition; // 5C
    PlayerEffect* mEffect; // 60
    bool mIsActionChanged; // 64
    u8 unk65[0x3];
    PlayerStandUpChecker* mStandUpChecker; // 68
    PlayerBindPuppetInfo* mBindPuppetInfo; // 6C
    PlayerLandTrigger* mLandTrigger; // 70
    PlayerJumpCounter* mJumpCounter; // 74
    f32 unk78; // 78
    PlayerActionFlag* unk7C; // 7C
    PlayerDamageJudge* mDamageJudge; // 80
    PlayerSuperStarDashCounter* mSuperStarDashCounter; // 84
    PlayerActionResetter* mActionResetter; // 88
    PlayerAfterMoveUpdater* mAfterMoveUpdater; // 8C
    PlayerWaterFlow* mWaterFlow; // 90
    PlayerWaterHeightChecker* mWaterHeightChecker; // 94
    PlayerBodyTilt* mBodyTilt; // 98
    PlayerWallTouchInfo* mWallTouchInfo; // 9C
    PlayerGroundSpeedAverage* mGroundSpeedAverage; // A0
    PlayerJumpHeight* mJumpHeight; // A4
    PlayerMiniEndTrigger* mMiniEndTrigger; // A8
    PlayerWearBox* mWearBox; // AC
    PlayerStatue* mStatue; // B0
    IUsePlayerHipDropLand* mHipDropListener; // B4
    PlayerFallSlowlyState* unkB8; // B8
    PlayerVerticalLimitSkipFlag* unkBC; // BC
    PlayerFallDistance* mFallDistance; // C0
    PlayerPropellerFlownFlag* unkC4; // C4
    PlayerMoveDistance* mMoveDistance; // C8
    PlayerLandListenerHolder* mLandListenerHolder; // CC
    PlayerUpperPunchTimer* mUpperPunchTimer; // D0
    PlayerCeilingHitCounter* mCeilingHitCounter; // D4
    PlayerActionPropeller_5C* mPropeller; // D8
    IUsePlayerTailAttack* mTailAttack; // DC
    PlayerCountdown* unkE0; // E0
    bool mIsFirstUpdate; // E4
    u8 unkE5[0x3];
    f32 unkE8; // E8
    s32 mFrame; // EC
    PlayerActionNode* mSwimStandNode; // F0
    PlayerActionNode* mSwimNode; // F4
};

// 0x28 bytes, as far as is known
struct S_00132D0C_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// Turns the head of the player's current model toward a point.
// 0x8 bytes, as far as is known
class PlayerLookAtController
{
public:
    PlayerLookAtController(); // 001755BC
    void validateKeepOutOfView(); // 00175520
    void invalidateKeepOutOfView(); // 00175554
    void activate(); // 00175548
    void setTarget(const sead::Vector3f& target); // 0017557C

    bool mIsActive; // 0
    u8 unk1[0x3];
    PlayerModelHolder* mModelHolder; // 4
};

// 0xc bytes, as far as is known
struct S_00309334
{
    s32 unk0; // 0
    S_C_003C6828_94* unk4; // 4
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_0018201C__0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x8c bytes, as far as is known
struct S_00132A28_74
{
    u8 unk0[0x88];
    PlayerActionResetter* unk88; // 88
};

// 0x68 bytes, as far as is known
struct S_00132A28_78_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

// 0x34 bytes, as far as is known
struct S_00132D0C_8_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x2c bytes, as far as is known
struct S_001332D4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x8 bytes, as far as is known
struct S_00143780
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xa0 bytes, as far as is known
class PlayerAnimFrameCtrl
{
public:
    PlayerAnimFrameCtrl(); // 0018F350
    f32 getCurrentFrame(); // 0032C73C
    void updateFromActor(al::LiveActor* actor); // 0018F120
    void update(); // 0018F2C0
    void start(al::LiveActor* actor, const sead::SafeString& animName); // 0018F150
    void setFrame(f32 frame); // 0018F308

    sead::FixedSafeString<128> mAnimName; // 0
    bool mIsLoop; // 8C
    u8 unk8D[0x3];
    f32 mFrame; // 90
    f32 mFrameMax; // 94
    f32 mFrameRate; // 98
    bool mIsStart; // 9C
    u8 unk9D[0x3];
};

// 0xc bytes, as far as is known
struct S_0015B7AC_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0015B7AC_1C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0015B7AC_10
{
    S_0015B7AC_10_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0015B7AC_10_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    S_0015B7AC_10_0_C* unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0015B7AC_10_0_C
{
    sead::SafeString unk0; // 0
    u8 unk8[0x8];
};

// 0x18 bytes, as far as is known
struct S_00173604_0_4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_00173604_0_C_8
{
    u8 unk0[0x10];
    S_00173604_0_C_8_10* unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_00173604_0_C_8_10_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_00181D98_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00181F08_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00181F08_18
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_00181F08_C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_00181F08_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0018201C___4
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0018B620
{
    u8 unk0[0x4];
    S_0018B620_4* unk4; // 4
    S_0018B620_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0018B620_4
{
    u8 unk0[0x8];
    S_0018B620_4_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0018B620_4_8
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0018B620_8
{
    u8 unk0[0x8];
    S_0018B620_8_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0018B620_8_8
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_0018FA50_C_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x8 bytes, as far as is known
struct S_0018FA50_8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001955A8
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0018201C__8
{
    S_0018201C__8_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0018201C__8_0
{
    u8 unk0[0x4];
    S_0018201C__8_0_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00197F3C_4
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_00198558_10_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x28 bytes, as far as is known
struct S_00198828_0_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_0018201C_14
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0018201C_C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x48 bytes, as far as is known
struct S_0018201C_4_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
};

// 0x8 bytes, as far as is known
struct S_0018201C_8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0018201C_10_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Hides the player's model, shadow and silhouette as long as anyone asks for it.
// 0x14 bytes, as far as is known
class PlayerModelHideRequester
{
public:
    PlayerModelHideRequester(IUsePlayerModelHide* modelHolder); // 0019FBE0
    void update(); // 0019FB38
    PlayerModelHideRequest* createRequest(); // 0026E570

    sead::ListNode mRequestList; // 0
    s32 mRequestNum; // 8
    s32 mNodeOffset; // C
    IUsePlayerModelHide* mModelHolder; // 10
};

// 0x30 bytes, as far as is known
struct S_0019FC00_
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0xc];
    s32 unk1C; // 1C
    u8 unk20[0xc];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
class PlayerCeilingHitCounter
{
public:
    PlayerCeilingHitCounter(); // 001A820C
    void update(PlayerTrigger* trigger); // 001A81BC

    s32 mFrame; // 0
};

// 0x4 bytes, as far as is known
class PlayerCountdown
{
public:
    PlayerCountdown(); // 001B4D78
    void update(); // 001B4D64
    void start(); // 001B4D44

    s32 mFrame; // 0
};

// 0x10 bytes, as far as is known
struct S_001B80EC__0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x1c bytes, as far as is known
struct S_001B80EC_24_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x8 bytes, as far as is known
struct S_001B8A60_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x38 bytes, as far as is known
struct S_001BF6E8_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001DEA24_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001E5780_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001E726C_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001E79E8_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001E881C_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001E95C8_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_0019FB38_8
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
struct S_0026E978_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_0026E994_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_0026E9B0
{
    u8 unk0[0x28];
    S_0026E9B0_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_0026E9B0_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_0026E9CC_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_0026EA88
{
    u8 unk0[0x28];
    S_0026EA88_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_0026EA88_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_0026EBE0
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class PlayerActorInitInfo
{
public:
    PlayerActorInitInfo(); // 0027687C

    PlayerArchiveNames* mArchiveNames; // 0
    PlayerAnimArchiveNames* mAnimArchiveNames; // 4
    PlayerSoundReplacer* mSoundReplacer; // 8
};

// 0x8 bytes, as far as is known
class PlayerAfterMoveUpdater
{
public:
    void update(); // 002D4124

    u8 unk0[0x4];
    PlayerActor* mPlayer; // 4
};

// 0x4c bytes, as far as is known
struct S_001316F0_74
{
    sead::Vector3f* unk0; // 0
    u8 unk4[0x10];
    S_001316F0_74_14* unk14; // 14
    u8 unk18[0x30];
    s32 unk48; // 48
};

// 0x28 bytes, as far as is known
struct S_001316F0_74_14_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x20 bytes, as far as is known
struct S_001316F0_98_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_001814A4_EC
{
    u8 unk0[0x4];
};

// Creates the player's actions, a node for each and the edges between them with their conditions.
// 0x24 bytes, as far as is known
class PlayerActionGraphBuilder
{
public:
    PlayerActionGraphBuilder(); // 001B4650
    PlayerActionGraph* build(PlayerParts* parts); // 001A956C

    PlayerActionNode* mBindNode; // 0
    PlayerActionNode* mDeadNode; // 4
    PlayerActionNode* mResetNode; // 8
    PlayerActionNode* mMoveNode; // C
    PlayerActionBind_8* mBindEndListener; // 10
    PlayerActionMove_4* mMoveDash; // 14
    PlayerActionPropeller_5C* mPropeller; // 18
    PlayerActionNode* mSwimStandNode; // 1C
    PlayerActionNode* mSwimNode; // 20
};

// 0x2c bytes, as far as is known
struct S_00326A54_124
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x14];
    S_00326A54_124_28* unk28; // 28
};

// 0x55 bytes, as far as is known
struct S_00326A54_124_28
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x10 bytes, as far as is known
struct S_00326A54_98_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x1c bytes, as far as is known
struct S_00326B68_7C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_0036BC24_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0036BC24
{
    s32 unk0; // 0
};

// Makes the model blink while damage doesn't count.
// 0x1c bytes, as far as is known
class PlayerInvincibleBlinker
{
public:
    PlayerInvincibleBlinker(PlayerDamageInvalidTimer* damageInvalidTimer, PlayerFigureBlinker* a2, PlayerSuperStar* superStar, PlayerStateInfo* stateInfo, PlayerFigureStatus* figureStatus, PlayerModelHideRequest* hideRequest); // 0018201C
    void update(); // 00181F08

    PlayerDamageInvalidTimer* mDamageInvalidTimer; // 0
    PlayerFigureBlinker* mFigureBlinker; // 4
    PlayerSuperStar* mSuperStar; // 8
    PlayerStateInfo* mStateInfo; // C
    PlayerFigureStatus* mFigureStatus; // 10
    PlayerModelHideRequest* mHideRequest; // 14
    u32 mFrame; // 18
};

// Bubbles, water columns and ripples when the player is in water or goes in or out.
// 0x28 bytes, as far as is known
class PlayerWaterEffect
{
public:
    PlayerWaterEffect(PlayerProperty* property, const al::ActorInitInfo& info, PlayerWaterHeightChecker* waterHeightChecker); // 001B856C
    void updateBubble(bool isInWater); // 001B80EC
    void updateWaterColumn(bool isInWater); // 001B82DC
    void update(); // 001B8410
    void updateRipple(); // 001B844C

    sead::PtrArrayImpl* mFreeBubbles; // 0
    sead::PtrArrayImpl* mLiveBubbles; // 4
    f32 mBubbleDistance; // 8
    s32 mBubbleIndex; // C
    sead::PtrArrayImpl* mFreeWaterColumns; // 10
    sead::PtrArrayImpl* mLiveWaterColumns; // 14
    PlayerProperty* mProperty; // 18
    bool mIsInWater; // 1C
    u8 unk1D[0x3];
    PlayerWaterHeightChecker* mWaterHeightChecker; // 20
    al::EffectObj* mRipple; // 24
};

// Puts foot prints on the ground at the frames that the animation's file lists.
// 0x30 bytes, as far as is known
class FootPrintController
{
public:
    FootPrintController(al::LiveActor* actor, const char* archiveName, FootPrintController* shareWith); // 0015C220
    void put(const sead::Vector3f& offset); // 0015B7AC
    void addModel(const al::ActorInitInfo& info, const char* materialName, const char* modelName, const char* animType, const char* animName); // 0015BC88
    void loadActions(); // 0015BE74
    void update(); // 0015C0D8

    al::LiveActor* mActor; // 0
    al::ByamlIter* mIter; // 4
    s32 mActionNumMax; // 8
    s32 mActionNum; // C
    FootPrintAction** mActions; // 10
    sead::ListNode mModelList; // 14
    s32 mModelNum; // 1C
    s32 mModelListNodeOffset; // 20
    sead::PtrArrayImpl* mShownPrints; // 24
    const char* mLastActionName; // 28
    f32 mLastFrame; // 2C
};

// 0x4 bytes, as far as is known
struct S_00132A28_78
{
    S_00132A28_78_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_00132D0C_4
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x18];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_00132D0C_8
{
    S_00132D0C_8_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00173604_0_C
{
    u8 unk0[0x4];
    S_00173604_0_C* unk4; // 4
    S_00173604_0_C_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00173604_0_C_8_10
{
    S_00173604_0_C_8_10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00181D98_0
{
    S_00181D98_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00181F08_C
{
    S_00181F08_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00181F08_14
{
    S_00181F08_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00182038_4
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_00182E50_4
{
    s32 unk0; // 0
    u8 unk4[0xd];
    u8 unk11; // 11
    u8 unk12[0x2];
};

// 0x4 bytes, as far as is known
struct S_0018201C___8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018FA50_C
{
    S_0018FA50_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018FA50_8
{
    S_0018FA50_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018FA50_14
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018FA50_18
{
    S_0018FA50_18_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0018FA50_18_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0018FA50_10
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018FB84_4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018201C__8_0_4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00198558_C
{
    s32* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_00198558_14
{
    u8 unk0[0x18];
    sead::Vector3f unk18; // 18
    sead::Vector3f unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_00198558_10
{
    S_00198558_10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00198828_0
{
    S_00198828_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018201C_C
{
    S_0018201C_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018201C_4
{
    S_0018201C_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018201C_8
{
    S_0018201C_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018201C_10
{
    S_0018201C_10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001A81BC_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001B80EC_
{
    S_001B80EC__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001B80EC_C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00251D58
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001B80EC_24
{
    S_001B80EC_24_0* unk0; // 0
};

// 0x7 bytes, as far as is known
struct S_001B8A60_8
{
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5; // 5
    u8 unk6; // 6
};

// 0x4 bytes, as far as is known
struct S_001BF6E8_28
{
    S_001BF6E8_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DEA24_28
{
    S_001DEA24_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E5780_28
{
    S_001E5780_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E726C_28
{
    S_001E726C_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E79E8_28
{
    S_001E79E8_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E881C_28
{
    S_001E881C_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E95C8_28
{
    S_001E95C8_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026E978_28
{
    S_0026E978_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026E994_28
{
    S_0026E994_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026E9B0_28
{
    S_0026E9B0_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026E9CC_28
{
    S_0026E9CC_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026EA88_28
{
    S_0026EA88_28_0* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_002768A4
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// The effects of walking, running and dashing, and how the figure changes them.
// 0x28 bytes, as far as is known
class PlayerMoveEffect
{
public:
    PlayerMoveEffect(); // 001BB390
    void deleteEffect(); // 0026DE64
    void emitEffect(); // 001BAFA8
    void setOnGround(bool isOnGround); // 001BB194
    void update(); // 001BB1BC

    PlayerAnimator* mAnimator; // 0
    PlayerEffect* mEffect; // 4
    PlayerSound* mSound; // 8
    PlayerModelHolder* mModelHolder; // C
    PlayerModel* mModel; // 10
    PlayerMoveAnim mMoveAnim; // 14
    bool mIsOnGround; // 18
    bool mIsOnGroundBefore; // 19
    u8 unk1A[0x2];
    s32 mLandFrame; // 1C
    s32 mDashVoiceInterval; // 20
    bool mIsRequestDashSe; // 24
    u8 unk25[0x3];
};

// 0x4 bytes, as far as is known
struct S_001316F0_74_14
{
    S_001316F0_74_14_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_001316F0_A4
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x18];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_001316F0_98
{
    S_001316F0_98_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001316F0_148
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001316F0_158
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001316F0_150
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001316F0_14C
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001316F0_154
{
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerTrigger
{
public:
    PlayerTrigger(); // 0014378C
    void clearSensorTrigger(); // 00143774
    void clearCollisionTrigger(); // 00143780
    void set(PlayerCollisionTrigger trigger); // 0026E7A4
    bool isOn(PlayerCollisionTrigger trigger); // 0026EA38
    bool isOn(PlayerSensorTrigger trigger); // 0026EA58
    void set(PlayerSensorTrigger trigger); // 0026EBE0

    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
class PlayerActionResetter
{
public:
    PlayerActionResetter(); // 001B8A8C
    void reset(); // 001B8A60

    PlayerActionGraph* mActionGraph; // 0
    PlayerActionNode* mNode; // 4
    PlayerLandTrigger* mLandTrigger; // 8
};

// 0x10 bytes, as far as is known
class PlayerLandListenerHolder
{
public:
    PlayerLandListenerHolder(); // 0019FA90
    void update(); // 0019F994
    void append(void* listener); // 002187BC

    PlayerLandListenerList* mList; // 0
    PlayerLandTrigger* mLandTrigger; // 4
    PlayerTrigger* mTrigger; // 8
    PlayerActionGraph* mActionGraph; // C
};

// Tells in which frame the player lands.
// 0x8 bytes, as far as is known
class PlayerLandTrigger
{
public:
    PlayerLandTrigger(PlayerCollision* collision); // 00198880
    void update(); // 00198828

    PlayerCollision* mCollision; // 0
    bool mIsOnGroundBefore; // 4
    bool mIsLand; // 5
    bool mIsForceLand; // 6
    u8 unk7[0x1];
};

// 0x8 bytes, as far as is known
class PlayerBindFrameCounter
{
public:
    PlayerBindFrameCounter(PlayerActionGraph* actionGraph); // 00182060
    void update(); // 00182038

    PlayerActionGraph* mActionGraph; // 0
    u32 mFrame; // 4
};

// 0x4 bytes, as far as is known
struct S_00326A54_98
{
    S_00326A54_98_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00326B68_7C
{
    S_00326B68_7C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
class PlayerBinder
{
public:
    PlayerBinder(IUsePlayerBind* bindable, PlayerActionBind_8* bindEndListener, PlayerActionGraph* actionGraph, PlayerActionNode* bindNode); // 00181EB8
    void update(); // 00181D98
    void endBind(); // 00181E7C

    IUsePlayerBind* mBindable; // 0
    PlayerActionBind_8* mBindEndListener; // 4
    PlayerActionGraph* mActionGraph; // 8
    PlayerActionNode* mBindNode; // C
    s32 mInterval; // 10
};

// Goes through the six places where the player can touch the ground, walls and ceiling.
// 0x8 bytes, as far as is known
class PlayerCollisionHitIterator
{
public:
    void next(); // 0026DC84
    void get(PlayerCollisionHit* hit); // 0026DC94
    bool isCollided(); // 0026DCF0
    bool isEnd(); // 0026DD4C
    void init(PlayerCollision* collision); // 0026DD60

    PlayerCollision* mCollision; // 0
    s32 mIndex; // 4
};

// Makes the player die at once, as when the time is up or the player was left behind by the picture.
// 0x8 bytes, as far as is known
class PlayerDeadStarter
{
public:
    void start(); // 0018143C

    PlayerActionGraph* mActionGraph; // 0
    PlayerActionNode* mDeadNode; // 4
};

// 0x4 bytes, as far as is known
class PlayerAction
{
public:
    SEAD_RTTI_BASE(PlayerAction);
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

};

// 0x4 bytes, as far as is known
class PlayerActionBind_8
{
public:
    virtual void onBindEnd() = 0; // v00

};

// 0x10 bytes, as far as is known
class PlayerLandListenerList
{
public:
    sead::ListNode mList; // 0
    s32 mNum; // 8
    s32 mNodeOffset; // C
};

namespace rp { void addPlayerInvincibleCombo(al::HitSensor* playerSensor, al::HitSensor* other); } // 00131A48
namespace rp { const char* getFootPrintAnimName(s32 index); } // 00184FFC
namespace rp { const char* getFootPrintAnimType(s32 index); } // 00185038
namespace rp { const char* getFootPrintModelName(s32 index); } // 001850D8
namespace rp { s32 getFootPrintNum(); } // 00185114
namespace rp { const char* getFootPrintMaterialName(s32 index); } // 0018518C
namespace rp { bool isExistFootPrint(); } // 001851C8
namespace al { bool sendMsg62(al::HitSensor* receiver, al::HitSensor* sender); } // 001BF6E8
namespace rp { bool isMsgBindEnd(u32 msg); } // 001C2EC0
namespace al { bool isPadReleaseY(s32 port); } // 001C80F8
namespace al { al::HitSensor* addHitSensorEye(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius); } // 001CD4C4
namespace al { bool isMsg42(u32 msg); } // 001CD7DC
namespace rp { void setBgmInWater(bool isInWater); } // 001D578C
namespace rp { const char* getFloorMaterialName(const al::Triangle& triangle); } // 001DD000
namespace al { bool isMsg43(u32 msg); } // 001DD1E8
namespace rp { bool sendMsgItemGet(al::HitSensor* receiver, al::HitSensor* sender); } // 001DEA24
namespace al { void sendMsgPlayerTailAttack(al::HitSensor* receiver, al::HitSensor* sender); } // 001E34C0
namespace al { bool sendMsg3(al::HitSensor* receiver, al::HitSensor* sender); } // 001E5780
namespace al { void initExecutorPlayer(al::LiveActor* actor, const al::ActorInitInfo& info); } // 001E6224
namespace al { bool sendMsg15(al::HitSensor* receiver, al::HitSensor* sender); } // 001E726C
namespace al { bool sendMsg7(al::HitSensor* receiver, al::HitSensor* sender); } // 001E79E8
namespace al { bool sendMsg10(al::HitSensor* receiver, al::HitSensor* sender); } // 001E881C
namespace al { bool sendMsg11(al::HitSensor* receiver, al::HitSensor* sender); } // 001E95C8
namespace al { void validateHitSensor(al::LiveActor* actor, const char* name); } // 001EBB08
namespace al { bool isPadTriggerR(s32 port); } // 00225950
namespace al { bool isPadTriggerL(s32 port); } // 00225958
void sortPtrArray(sead::PtrArrayImpl* array, void* compare); // 00251D58
namespace al { void stopStarBgm(s32 fadeFrames); } // 00252F1C
namespace rp { bool isInPlayerControlOffArea(const sead::Vector3f& position); } // 0026DC40
namespace al { al::AreaObj* findAreaObj(const char* name, const sead::Vector3f& position); } // 0026DD6C
namespace al { bool isExistSceneAudio(); } // 0026DD90
namespace al { const char* getPlayingActionName(al::LiveActor* actor); } // 0026DE2C
namespace rp { PlayerConst* getPlayerConst(); } // 0026E1D4
namespace al { al::HitSensor* addHitSensorPlayer(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius); } // 0026E5CC
void makeQuat(sead::Quatf* out, f32 angleX, f32 angleY, f32 angleZ); // 0026E66C
namespace al { sead::Vector3f& getRotate(al::LiveActor* actor); } // 0026E72C
f32 asinF(f32 x); // 0026E824
namespace al { bool sendMsgPlayerKick(al::HitSensor* receiver, al::HitSensor* sender); } // 0026E95C
namespace al { bool sendMsgPlayerStatueTouch(al::HitSensor* receiver, al::HitSensor* sender); } // 0026E978
namespace al { bool sendMsgPlayerTrample(al::HitSensor* receiver, al::HitSensor* sender); } // 0026E994
namespace al { bool sendMsg9(al::HitSensor* receiver, al::HitSensor* sender); } // 0026E9B0
namespace al { bool sendMsgPlayerHipDrop(al::HitSensor* receiver, al::HitSensor* sender); } // 0026E9CC
namespace al { bool isSensorKickKoura(al::HitSensor* sensor); } // 0026E9E8
namespace al { bool isSensorBindable(al::HitSensor* sensor); } // 0026E9FC
namespace al { bool isSensorValid(al::HitSensor* sensor); } // 0026EA6C
namespace al { bool sendMsgPlayerInvincibleAttack(al::HitSensor* receiver, al::HitSensor* sender); } // 0026EA88
namespace rp { bool isActionBind(PlayerAction* action); } // 0026EAE4
namespace rp { bool isMsgEnemyAttack(u32 msg); } // 0026EBF4
namespace al { bool isSensorEye(al::HitSensor* sensor); } // 0026EC08
namespace al { void sendMsg58(al::HitSensor* receiver, al::HitSensor* sender); } // 0026EC1C
namespace rp { void createPlayerConst(); } // 002CC994
namespace rp { PlayerConstHolder* getPlayerConstHolder(); } // 002CE6F8
namespace rp { bool isPadHoldLR(s32 port); } // 002CE9D0
namespace rp { bool isPadHoldStatue(s32 port); } // 002CEC68
namespace rp { bool isPadHoldAction(s32 port); } // 002CEC94
namespace rp { bool isPadTriggerSquat(s32 port); } // 002CF150
namespace rp { bool isPadTriggerLR(s32 port); } // 002CF418
namespace rp { bool isPadTriggerStatue(s32 port); } // 002CF5F4
namespace rp { bool isPadTriggerAction(s32 port); } // 002CF620
namespace rp { void setShadowSizeRateInAir(al::LiveActor* actor); } // 002CF7C4
namespace rp { void setShadowSizeRateOnGround(al::LiveActor* actor); } // 002D056C
namespace rp { void resetPlayerSeqVariable(); } // 002D0D80
namespace al { bool isPadReleaseX(s32 port); } // 002D5330
namespace al { bool isPadRelease(s32 port, u32 mask); } // 002D5338
namespace rp { void calcFigureAfterDamage(PlayerFigure* outFigure, s32 self, const PlayerFigure& figure); } // 0036BC24

extern u8 data_003ADD2C[];
extern PlayerHitSensorParams sPlayerHitSensorParams[7];
extern PlayerHitSensorParams sPlayerHitSensorParamsPole[7];
extern PlayerConstHolder* sPlayerConstHolder;
extern s32 data_003EFF50;
extern s32 data_003EFF54;
extern sead::Vector3f sShadowSizeRateInAir;
extern sead::Vector3f sWearBoxTailOffset;
extern PlayerFigure sFigureAfterDamage[7];
