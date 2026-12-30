#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorPoseKeeperBase; }
namespace al { class ActorPoseKeeperTFSV; }

// Keeps position, front, scale and velocity.
// 0x34 bytes
class al::ActorPoseKeeperTFSV
{
public:
    ActorPoseKeeperTFSV(); // 001DB7C0
    virtual sead::Vector3f* getRotate(); // 00334F08 v00
    virtual sead::Vector3f* getScale(); // 00334F80 v04
    virtual sead::Vector3f* getVelocity(); // 00334F70 v08
    virtual sead::Vector3f* getFront(); // 00334F78 v0C
    virtual sead::Quatf* getQuat(); // 00334EF0 v10
    virtual sead::Vector3f* getGravity(); // 00334EE4 v14
    virtual sead::Vector3f* getRotatePtr(); // 001DB6DC v18
    virtual sead::Vector3f* getScalePtr(); // 001DB734 v1C
    virtual sead::Vector3f* getVelocityPtr(); // 001DB770 v20
    virtual sead::Vector3f* getFrontPtr(); // 001DB72C v24
    virtual sead::Quatf* getQuatPtr(); // 001DB6CC v28
    virtual sead::Vector3f* getGravityPtr() { return NULL; } // never called: not in the game, v2C
    virtual void updatePoseRotate(const sead::Vector3f& rotate); // 001DB778 v30
    virtual void updatePoseQuat(const sead::Quatf& quat); // 0027A478 v34
    virtual void updatePoseMtx(sead::Matrix34f* mtx); // 001DB73C v38
    virtual void copyPose(al::ActorPoseKeeperBase* other); // 001DB6E4 v3C
    virtual void calcBaseMtx(sead::Matrix34f* mtx); // 00334F14 v40

    sead::Vector3f mTrans; // 4
    sead::Vector3f mFront; // 10
    sead::Vector3f mScale; // 1C
    sead::Vector3f mVelocity; // 28
};
