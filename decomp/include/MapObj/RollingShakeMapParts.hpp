#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class RollingShakeMapPartsNrvShake;
class RollingShakeMapPartsNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// Wobbles when the player rolls into it.
// 0x70 bytes
class RollingShakeMapParts : public al::MapObjActor
{
public:
    RollingShakeMapParts(const sead::SafeString& name); // 00199648
    virtual void init(const al::ActorInitInfo& info); // 00199484 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0019942C v34
    void exeShake(); // 0019950C

    sead::Quatf mInitQuat; // 60
};

extern RollingShakeMapPartsNrvWait sRollingShakeMapPartsNrvWait;
extern RollingShakeMapPartsNrvShake sRollingShakeMapPartsNrvShake;
