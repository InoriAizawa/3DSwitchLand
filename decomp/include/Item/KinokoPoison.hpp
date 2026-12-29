#pragma once

#include "Enemy/IThrowable.hpp"
#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemMoveParam;
class KinokoPoisonNrvAppear;
class KinokoPoisonNrvMove;
class KinokoPoisonNrvPopUpAbove;
class KinokoPoisonNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x6c bytes
class KinokoPoison : public al::MapObjActor, public IThrowable, public IAppearItem
{
public:
    KinokoPoison(const sead::SafeString& name); // 0013C6B8
    virtual void init(const al::ActorInitInfo& info); // 0013C4F8 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0013C474 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013C31C v34
    virtual bool isEnableThrow() { return true; } // 00376EC8 for its second parent, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v64
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v68
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 0013C4EC v6C
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat) {} // 00375D08 for its second parent, v70
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v74
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v78
    void appearPopUpByPose(); // 0013C400
    void turnToPlayer(f32 degree); // 0017E684

    ItemMoveParam* mMoveParam; // 68
};

extern KinokoPoisonNrvAppear sKinokoPoisonNrvAppear;
extern KinokoPoisonNrvPopUpAbove sKinokoPoisonNrvPopUpAbove;
extern KinokoPoisonNrvMove sKinokoPoisonNrvMove;
extern KinokoPoisonNrvWait sKinokoPoisonNrvWait;
