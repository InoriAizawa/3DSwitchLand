#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DossunTrace;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }

// A Thwomp: falls when the player comes near below it and goes up again slowly.
// 0x9c bytes
class Dossun : public al::MapObjActor
{
public:
    Dossun(const sead::SafeString& name); // 00304890
    virtual void init(const al::ActorInitInfo& info); // 003045A8 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00304508 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003043BC v34
    bool isSensorBesideBody(al::HitSensor* sensor); // 00374E5C
    bool isSensorUnderBody(al::HitSensor* sensor); // 003750A8
    bool isSensorPressed(al::HitSensor* sensor); // 00374FB8
    bool isPlayerNear(); // 00374D10

    sead::Vector3f mLandTrans; // 60
    sead::Vector3f mClippingTrans; // 6C
    f32 mHeight; // 78
    sead::Vector3f mSideDir; // 7C
    sead::Vector3f mUpDir; // 88
    DossunTrace* mTraceModel; // 94
    al::BreakModel* mBreakModel; // 98
};
