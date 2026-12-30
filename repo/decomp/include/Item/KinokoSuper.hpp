#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemMoveParam;
class ItemStateScale;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x6c bytes
class KinokoSuper : public al::MapObjActor, public IAppearItem
{
public:
    KinokoSuper(const sead::SafeString& name); // 0027A988
    virtual void init(const al::ActorInitInfo& info); // 0012D788 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012D638 v34
    virtual void control(); // 0012DA14 v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 0012D77C v64
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat); // v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70
    void appearPopUpForwardByPose(); // 0012D6D0

    ItemMoveParam* mMoveParam; // 64
    ItemStateScale* mScaleState; // 68
};
