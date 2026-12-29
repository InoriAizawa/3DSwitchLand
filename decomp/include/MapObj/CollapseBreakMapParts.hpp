#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CollapseBreakMapPartsNrvSign;
class CollapseBreakMapPartsNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace alNerveFunction { class NerveActionCollector; }

// Ground that falls after the player has stepped on it; a model of its own shows how it breaks apart.
// 0x80 bytes
class CollapseBreakMapParts : public al::MapObjActor
{
public:
    CollapseBreakMapParts(const sead::SafeString& name); // 0019B9F4
    virtual void init(const al::ActorInitInfo& info); // 0019B66C v04
    virtual void kill(); // 0019B8EC v14
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0019B534 v34
    void startBreak(); // 0019B97C
    void startFall(); // 0019B8F0

    al::LiveActor* mBreakModel; // 60
    s32 mFallTime; // 64
    s32 mSignTime; // 68
    f32 unk6C; // 6C
    bool mIsFallByMsg53; // 70
    bool mIsFallByTouch; // 71
    u8 unk72[0x2];
    sead::Vector3f mClippingCenter; // 74
};

extern u8 data_003D5D9C[];
extern CollapseBreakMapPartsNrvWait sCollapseBreakMapPartsNrvWait;
extern CollapseBreakMapPartsNrvSign sCollapseBreakMapPartsNrvSign;
extern alNerveFunction::NerveActionCollector sCollapseBreakMapPartsNerveActionCollector;
