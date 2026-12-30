#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class LifeTimer;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// One of a course's three Star Medals.
// 0xb8 bytes
class CoinCollect : public al::MapObjActor
{
public:
    CoinCollect(const sead::SafeString& name); // 0027AA2C
    virtual void init(const al::ActorInitInfo& info); // 0012B010 v04
    virtual void initAfterPlacement(); // 0012AC6C v08
    virtual void makeActorAppeared(); // 0012AC44 v10
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012AA50 v34
    void appearFromEnemy(const sead::Vector3f& trans, const sead::Quatf& quat); // 0012AB6C
    void appearThrow(const sead::Vector3f& startTrans); // 0012ABF0
    void appearBound(const sead::Vector3f& trans); // 0012ADDC
    void exeBound(); // 0012AE24
    void startMove(); // 0012B3AC

    al::MtxConnector* mMtxConnector; // 60
    LifeTimer* mLifeTimer; // 64
    sead::Vector3f mInitTrans; // 68
    sead::Quatf mInitQuat; // 74
    s32 mCollectCoinIndex; // 84
    s32 mLifeTime; // 88
    f32 mRailSpeed; // 8C
    sead::Vector3f mClippingCenter; // 90
    bool mIsConnect; // 9C
    bool mIsMystery; // 9D
    bool mIsStopAtRailEnd; // 9E
    bool mIsFixCoinCount; // 9F
    sead::Vector3f mCoinAppearOffset; // A0
    sead::Vector3f mThrowStartTrans; // AC
};
