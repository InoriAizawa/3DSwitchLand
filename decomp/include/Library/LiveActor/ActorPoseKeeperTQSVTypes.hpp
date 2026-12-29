#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorPoseKeeperBase; }
namespace al { class ActorPoseKeeperTQSV; }

// Keeps position, quaternion, scale and velocity.
// 0x38 bytes
class al::ActorPoseKeeperTQSV
{
public:
    ActorPoseKeeperTQSV(); // 001DB8AC
    virtual sead::Vector3f* getRotate(); // v00
    virtual sead::Vector3f* getScale(); // 0033506C v04
    virtual sead::Vector3f* getVelocity(); // 0033505C v08
    virtual sead::Vector3f* getFront(); // 00334EFC v0C
    virtual sead::Quatf* getQuat(); // 00335064 v10
    virtual sead::Vector3f* getGravity(); // v14
    virtual sead::Vector3f* getRotatePtr(); // v18
    virtual sead::Vector3f* getScalePtr(); // 001DB820 v1C
    virtual sead::Vector3f* getVelocityPtr(); // 001DB858 v20
    virtual sead::Vector3f* getFrontPtr(); // 001DB6D4 v24
    virtual sead::Quatf* getQuatPtr(); // 001DB818 v28
    virtual sead::Vector3f* getGravityPtr() { return NULL; } // never called: not in the game, v2C
    virtual void updatePoseRotate(const sead::Vector3f& rotate); // 001DB884 v30
    virtual void updatePoseQuat(const sead::Quatf& quat); // 001DB860 v34
    virtual void updatePoseMtx(sead::Matrix34f* mtx); // 001DB828 v38
    virtual void copyPose(al::ActorPoseKeeperBase* other); // v3C
    virtual void calcBaseMtx(sead::Matrix34f* mtx); // 00334F88 v40

    sead::Vector3f mTrans; // 4
    sead::Quatf mQuat; // 10
    sead::Vector3f mScale; // 20
    sead::Vector3f mVelocity; // 2C
};
