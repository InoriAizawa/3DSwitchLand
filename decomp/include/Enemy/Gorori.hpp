#pragma once

#include "Enemy/IThrowable.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GororiGenerator;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class TriangleFilterBase; }

// A rock that rolls along the floor, turns around at walls and other rocks, and can be held and thrown.
// 0xf8 bytes
class Gorori : public al::MapObjActor, public IThrowable
{
public:
    Gorori(const sead::SafeString& name); // 0026AB7C
    virtual void init(const al::ActorInitInfo& info); // 0030563C v04
    virtual void appear(); // 00305840 v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00304E30 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00304A28 v34
    virtual bool isEnableThrow(); // v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v64
    virtual void hold(sead::Matrix34f* holdMtx, sead::Vector3f* holdOffset); // v68
    virtual void startThrow(const sead::Vector3f& velocity); // v6C
    void startBreak(); // 00218A78
    void appearCountUpCoin(); // 00304918
    bool reflectOtherGorori(al::HitSensor* self, al::HitSensor* other, f32 rate); // 00305CAC
    void initWithArchiveName(const char* archiveName, const al::ActorInitInfo& info); // 0030506C
    void setSpeed(s32 speed); // 00305EC4
    void startMove(); // 00305EFC
    bool isPrepare(); // 00375204
    void updateEffect(bool isOnGround, f32 playerDistanceSquared); // 00305180
    void updateVelocity(bool isOnGround); // 00305330
    bool reflectWall(const sead::Vector3f& normal, const sead::Vector3f& hitPos, f32 rate); // 00305D88
    void updateRoll(bool isOnGround); // 00304C58
    void exeMove(); // 003058A4
    void setBig(); // 00305EB8

    f32 mSpeed; // 64
    al::LiveActor* mBreakModel; // 68
    al::TriangleFilterBase* mTriangleFilter; // 6C
    GororiGenerator* mGenerator; // 70
    s32 mReflectTimer; // 74
    s32 mFilterStep; // 78
    bool mIsOnGround; // 7C
    bool mIsEmitMoveEffect; // 7D
    u8 unk7E[0x2];
    s32 mTimeInAir; // 80
    sead::Matrix34f mMoveEffectMtx; // 84
    sead::Matrix34f mLandEffectMtx; // B4
    bool mIsBig; // E4
    u8 unkE5[0x3];
    s32 mReflectCount; // E8
    bool mIsReflected; // EC
    bool mIsStartLaunchReaction; // ED
    u8 unkEE[0x2];
    sead::Matrix34f* mHoldMtx; // F0
    sead::Vector3f* mHoldOffset; // F4
};
