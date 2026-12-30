#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003C85B4_70;
class SwingMapParts;
class SwingMapPartsNrvSwing;
class SwingMapPartsNrvWaitSwitch;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class SwingMovement; }

// 0x1c bytes, as far as is known
struct S_C_003C85B4_70
{
    u8 unk0[0x18];
    f32 unk18; // 18
};

// A piece of the map that swings around its side axis; with Arg7 it waits until the player steps on it, with a switch until that is on.
// 0x78 bytes
class SwingMapParts : public al::MapObjActor
{
public:
    SwingMapParts(const sead::SafeString& name); // 00144FF0
    virtual void init(const al::ActorInitInfo& info); // 00144E90 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00144E34 v34
    virtual void control(); // 00274334 v4C
    void startByStageSwitch(); // 00144FBC

    sead::Quatf mStartQuat; // 60
    al::SwingMovement* mSwingMovement; // 70
    bool mIsStartByTouch; // 74
    u8 unk75[0x3];
};

extern SwingMapPartsNrvWaitSwitch sSwingMapPartsNrvWaitSwitch;
extern SwingMapPartsNrvSwing sSwingMapPartsNrvSwing;
