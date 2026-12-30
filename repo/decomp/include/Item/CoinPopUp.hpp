#pragma once

#include "Enemy/IThrowable.hpp"
#include "Item/IUseItemPose.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class IUseCoinObserver;
class LifeTimer;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A coin that jumps out of something, or lies there for a while.
// 0x88 bytes
class CoinPopUp : public al::MapObjActor, public IThrowable, public IUseItemPose
{
public:
    CoinPopUp(IUseCoinObserver* listener); // 0031ADA4
    CoinPopUp(const sead::SafeString& name); // 0031AE5C
    virtual void init(const al::ActorInitInfo& info); // 0031AA50 v04
    virtual void makeActorAppeared(); // 0031A9A4 v10
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031A8E0 v34
    virtual bool isEnableThrow() { return true; } // 00377AC4 for its second parent, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v64
    virtual sead::Quatf& getItemQuat(); // v68
    virtual sead::Vector3f& getItemTrans(); // v6C
    virtual bool isGot(); // 00375B24 v70
    virtual s32 vf74() { return 0; } // never called: not in the game, v74
    void appearPopUp(const sead::Vector3f& trans, const sead::Vector3f& dir, bool isCountUp); // 00227F84
    void appearOnSpot(const sead::Vector3f& trans, const s32& lifeTime); // 0031A94C
    void appearWithVelocity(const sead::Vector3f& trans, const sead::Vector3f& velocity, bool isCountUp); // 0031A9C4

    IUseCoinObserver* mListener; // 68
    LifeTimer* mLifeTimer; // 6C
    sead::Quatf mPoseQuat; // 70
    s32 mBoundNum; // 80
    bool mIsCountUp; // 84
    bool mIsFellAgain; // 85
    u8 unk86[0x2];
};
