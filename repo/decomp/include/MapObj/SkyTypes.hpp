#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"

namespace al { class ActorInitInfo; }
namespace al { class Sky; }

// Stays where the camera is.
// 0x64 bytes
class al::Sky : public al::MapObjActor
{
public:
    Sky(const char* name); // 002D5034
    virtual void init(const al::ActorInitInfo& info); // 002D4FEC v04
    virtual void calcAnim(); // 0025AA10 v20

    sead::Vector3f* mCameraPos; // 60
};
