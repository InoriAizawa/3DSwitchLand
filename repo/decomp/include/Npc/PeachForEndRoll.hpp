#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }
namespace al { class MtxConnector; }

// 0x80 bytes
class PeachForEndRoll : public al::MapObjActor
{
public:
    PeachForEndRoll(const sead::SafeString& name); // 00136A80
    virtual void init(const al::ActorInitInfo& info); // 001369C0 v04
    virtual void control(); // 0032B994 v4C
    void setParentMtx(sead::Matrix34f* parentMtx); // 00187A1C

    sead::Quatf mBaseQuat; // 60
    sead::Vector3f mBaseTrans; // 70
    al::MtxConnector* mMtxConnector; // 7C
};
