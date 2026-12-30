#pragma once

#include "Enemy/IThrowable.hpp"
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

// 0x7c bytes
class KinokoOneUp : public al::MapObjActor, public IThrowable, public IAppearItem
{
public:
    KinokoOneUp(const sead::SafeString& name); // 0012D5DC
    virtual void init(const al::ActorInitInfo& info); // 0012D368 v04
    virtual void initAfterPlacement(); // 0012D31C v08
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012D174 v34
    virtual void control(); // 0012D5D4 v4C
    virtual bool isEnableThrow() { return true; } // 00376BEC for its second parent, v60
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v64
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat) {} // 00375C24 for its second parent, v68
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 0012D35C v6C
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v70
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v74
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v78
    void appearByStageSwitch(); // 0012D2D0
    void appearPopUpForwardByStageSwitch(); // 0012D224

    ItemMoveParam* mMoveParam; // 68
    ItemStateScale* mScaleState; // 6C
    sead::Vector3f mClippingCenter; // 70
};
