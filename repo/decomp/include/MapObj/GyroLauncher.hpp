#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DokanGuide;
class GyroInput;
class PlayerBindPuppet;
namespace al { class ActorInitInfo; }
namespace al { class CameraParamVision; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }
namespace al { class SimpleLayoutAppearWait; }

// 0xcc bytes
class GyroLauncher : public al::MapObjActor
{
public:
    GyroLauncher(const sead::SafeString& name); // 0013BAF8
    virtual void init(const al::ActorInitInfo& info); // 0013B5BC v04
    virtual void appear(); // 0027FF64 v0C
    virtual void kill(); // 0013B73C v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0013A7F8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013A478 v34
    virtual void control(); // 0013B8B8 v4C
    void endBind(); // 0013B8DC
    void endByWallHit(); // 0013A614
    void exeFly(); // 0013A7FC
    void updateFlyCamera(); // 0013ABAC
    void updateAim(); // 0013AE7C
    void updateFly(); // 0013B1D0
    bool isPredictLanding(s32 startStep, s32 endStep, s32 flyStep); // 0013B3F8
    void launch(); // 0013B740
    void exeBindStart(); // 0013B9BC

    PlayerBindPuppet* mPlayerPuppet; // 60
    s32 mFloorTouchTimer; // 64
    s32 mBindTimer; // 68
    f32 mLaunchSpeed; // 6C
    sead::Vector3f mLaunchDir; // 70
    sead::Quatf mStartQuat; // 7C
    sead::Vector3f mStartTrans; // 8C
    sead::Vector3f mInsideTrans; // 98
    GyroInput* mGyroInput; // A4
    al::CameraTicket* mAimCamera; // A8
    al::CameraTicket* mOverheadCamera; // AC
    al::CameraParamVision* mVisionParam; // B0
    sead::Vector3f mPrevAimDir; // B4
    bool mIsLandingPredicted; // C0
    u8 unkC1[0x3];
    al::SimpleLayoutAppearWait* mGyroGuide; // C4
    DokanGuide* mDokanGuide; // C8
};
