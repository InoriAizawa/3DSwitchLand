#pragma once

#include "Library/LiveActor/ActorPoseKeeperTFSVTypes.hpp"
#include "Math/Vector.hpp"

namespace al { class ActorPoseKeeperTFGSV; }

// Keeps position, front, gravity, scale and velocity.
// 0x40 bytes
class al::ActorPoseKeeperTFGSV : public al::ActorPoseKeeperTFSV
{
public:
    ActorPoseKeeperTFGSV(); // 001DD8B8
    virtual sead::Vector3f* getGravity(); // 00335298 v14
    virtual void calcBaseMtx(sead::Matrix34f* mtx); // 003352A0 v40

    sead::Vector3f mGravity; // 34
};
