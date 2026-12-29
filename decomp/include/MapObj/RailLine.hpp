#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// Draws the line of a rail.
// 0x90 bytes
class RailLine : public al::MapObjActor
{
public:
    RailLine(const sead::SafeString& name); // 0031874C
    virtual void init(const al::ActorInitInfo& info); // 0031852C v04
    void setLine(const sead::Vector3f& start, const sead::Vector3f& end); // 003185F4

    sead::Vector3f mTopTrans; // 60
    sead::Vector3f mClippingCenter; // 6C
    sead::Vector3f mStartPos; // 78
    sead::Vector3f mEndPos; // 84
};
