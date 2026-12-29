#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Punpun;
class PunpunMovePoint;
class PunpunStateShellAttackParam;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class PartsModel; }

// Pom Pom hides in her shell, jumps above the player or one of the linked places and drops.
// 0x6c bytes
class PunpunStateShellAttack : public al::NerveStateBase
{
public:
    PunpunStateShellAttack(Punpun* punpun, const al::ActorInitInfo& info, bool isUsePoints); // 0025D038
    virtual void appear(); // 001993E4 v10
    virtual void kill(); // 001993D0 v14
    virtual void control(); // 00199414 v1C
    void initPoints(const al::ActorInitInfo& info); // 00199134
    void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0025D6E8
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0025DB78
    bool isChangeShell(); // 0032D9A8
    void exeFall(); // 00198CA4
    void exeChangeShell(); // 00198DF4
    void selectNearestPoint(); // 001992AC
    void updateSpin(); // 002537E4
    bool isStartRecoverShell(); // 0032D9B4

    Punpun* mPunpun; // C
    al::PartsModel* mShell; // 10
    f32 mColliderRadius; // 14
    f32 mColliderOffsetY; // 18
    f32 mSensorRadius; // 1C
    sead::Vector3f mSensorOffset; // 20
    PunpunStateShellAttackParam* mParam; // 2C
    u8 unk30[0x4];
    sead::PtrArray<PunpunMovePoint> mPoints; // 34
    PunpunMovePoint** mCurrentPoint; // 40
    sead::Vector3f mStartTrans; // 44
    s32 mAttackNum; // 50
    sead::Vector3f mTarget; // 54
    bool mIsUsePoints; // 60
    u8 unk61[0x3];
    s32 mJumpStep; // 64
    s32 mTrampleInvalidTimer; // 68
};
