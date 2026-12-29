#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorPoseKeeperBase; }
namespace al { class ActorPoseKeeperTRSV; }

// Keeps position, rotation in degrees, scale and velocity.
// 0x34 bytes
class al::ActorPoseKeeperTRSV
{
public:
    ActorPoseKeeperTRSV(); // 0024ED24
    virtual sead::Vector3f* getRotate(); // 003350E8 v00
    virtual sead::Vector3f* getScale(); // 003350E0 v04
    virtual sead::Vector3f* getVelocity(); // 003350D8 v08
    virtual sead::Vector3f* getFront(); // v0C
    virtual sead::Quatf* getQuat(); // v10
    virtual sead::Vector3f* getGravity(); // v14
    virtual sead::Vector3f* getRotatePtr(); // 001DB910 v18
    virtual sead::Vector3f* getScalePtr(); // 001DB908 v1C
    virtual sead::Vector3f* getVelocityPtr(); // 001DBA18 v20
    virtual sead::Vector3f* getFrontPtr() { return NULL; } // v24
    virtual sead::Quatf* getQuatPtr() { return NULL; } // v28
    virtual sead::Vector3f* getGravityPtr() { return NULL; } // never called: not in the game, v2C
    virtual void updatePoseRotate(const sead::Vector3f& rotate); // 001DBB60 v30
    virtual void updatePoseQuat(const sead::Quatf& quat); // 001DBA20 v34
    virtual void updatePoseMtx(sead::Matrix34f* mtx); // 001DB918 v38
    virtual void copyPose(al::ActorPoseKeeperBase* other); // v3C
    virtual void calcBaseMtx(sead::Matrix34f* mtx); // 00335074 v40

    sead::Vector3f mTrans; // 4
    sead::Vector3f mRotate; // 10
    sead::Vector3f mScale; // 1C
    sead::Vector3f mVelocity; // 28
};
