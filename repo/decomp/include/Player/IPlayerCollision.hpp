#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerCollisionHit;

// 0x4 bytes, as far as is known
class IPlayerCollision
{
public:
    virtual void clear() = 0; // v00
    virtual void moveNoCollision() = 0; // v04
    virtual void moveInAir() = 0; // v08
    virtual void moveInAirNoGround() = 0; // v0C
    virtual void moveOnGround() = 0; // v10
    virtual void moveAlongBackWall() = 0; // v14
    virtual void push(const sead::Vector3f& pushVec) = 0; // v18
    virtual void takeOverGroundVelocity() = 0; // v1C
    virtual void clearInertia() = 0; // v20
    virtual bool isOnGround() = 0; // v24
    virtual bool isTouchFrontWall() = 0; // v28
    virtual bool isTouchBackWall() = 0; // v2C
    virtual bool isTouchCeiling() = 0; // v30
    virtual bool isTouchRightWall() = 0; // v34
    virtual bool isTouchLeftWall() = 0; // v38
    virtual bool isTouchUpperFrontWall() = 0; // v3C
    virtual void getGroundHit(PlayerCollisionHit* hit) = 0; // v40
    virtual void getFrontWallHit(PlayerCollisionHit* hit) = 0; // v44
    virtual void getBackWallHit(PlayerCollisionHit* hit) = 0; // v48
    virtual void getCeilingHit(PlayerCollisionHit* hit) = 0; // v4C
    virtual void getRightWallHit(PlayerCollisionHit* hit) = 0; // v50
    virtual void getLeftWallHit(PlayerCollisionHit* hit) = 0; // v54
    virtual void setSmallBody() = 0; // v58
    virtual void resetSmallBody() = 0; // v5C
    virtual void limitVelocity(u32 skipFlags) = 0; // v60

};
