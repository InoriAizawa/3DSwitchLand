#pragma once

#include "Item/IAppearItem.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemMoveParam;
class PatapataWing;
class PatapataWingNrvGot;
class PatapataWingNrvPlaced;
class PatapataWingNrvPopUpFront;
class PatapataWingNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class NerveStateBase; }

// 0x6c bytes
class PatapataWing : public al::MapObjActor, public IAppearItem
{
public:
    PatapataWing(const sead::SafeString& name); // 0013DBF0
    virtual void init(const al::ActorInitInfo& info); // 0013D9FC v04
    virtual void appear(); // 0013DBB4 v0C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013D94C v34
    virtual void control(); // 0013DBE8 v4C
    virtual void appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat); // v60
    virtual void appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat) {} // 00376EE0 for its second parent, v64
    virtual void appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat); // 0013D9F0 v68
    virtual void appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat); // v6C
    virtual void appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat); // v70

    ItemMoveParam* mMoveParam; // 64
    al::NerveStateBase* mScaleState; // 68
};

namespace rp { bool stockPatapataWing(const sead::Vector3f& trans, bool isPopUp); } // 002CF4AC

extern PatapataWingNrvPopUpFront sPatapataWingNrvPopUpFront;
extern PatapataWingNrvWait sPatapataWingNrvWait;
extern PatapataWingNrvGot sPatapataWingNrvGot;
extern PatapataWingNrvPlaced sPatapataWingNrvPlaced;
