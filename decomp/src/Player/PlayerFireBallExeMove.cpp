#include "Player/PlayerFireBallExeMove.hpp"

#include "Item/ItemAppearKinokoSuper.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Collision/CollidedCeiling.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Types.hpp"

void PlayerFireBall::exeMove()
{
    sead::Vector3f velocity;
    sead::Vector3f vector;
    al::AreaObj* areaObj = al::findAreaObj("WaterArea", al::getTrans(this));
    s32 isInWater = areaObj ? 1 : 0;
    al::setEffectInWater(&((al::IUseEffectKeeper&)*this), isInWater);
    if (isInWater != 0 && !mIsInWater && al::calcWaterSurfacePos(&mWaterSurfacePos, al::getTrans(this), areaObj, 100.0f)) al::emitEffect(&((al::IUseEffectKeeper&)*this), "WaterIn", &mWaterSurfacePos);
    u32 moveStep = mMoveStep;
    mIsInWater = isInWater;
    s32 moveStepMax = isInWater != 0 ? 0x3C : 0x2D;
    mMoveStep = (s32)moveStep + 1;
    if ((s32)moveStep + 1 < (u32)moveStepMax) {
        bool isTouching = al::isCollided(this);
        if (isTouching && (rp::isCollidedFloorCode2(this) || rp::isCollidedFloorCode3(this))) {
            al::startNerveAction(this, "DeadDeathCode");
            return;
        }
        bool v9 = al::isCollided(this);
        if (v9) mIsApplyGravity = true;
        f32 speedMax = isInWater != 0 ? 25.0f : 28.0f;
        sead::Vector3f* vector3f = &al::getVelocity(this);
        f32 x22 = vector3f->x;
        f32 y = vector3f->y;
        f32 z = vector3f->z;
        velocity.z = z;
        velocity.x = x22;
        velocity.y = y;
        velocity.y = 0.0f;
        if (__builtin_sqrtf(x22 * x22 + 0.0f * 0.0f + z * z) > speedMax) velocity.setMul(velocity, 0.97f);
        f32 x26 = velocity.x;
        f32 y2 = velocity.y;
        f32 z2 = velocity.z;
        f32 speed = __builtin_sqrtf(x26 * x26 + y2 * y2 + z2 * z2);
        if (speed < speedMax && speed > 0.0f) {
            f32 speedRate = speedMax / speed;
            velocity.x = x26 * speedRate;
            velocity.y = y2 * speedRate;
            velocity.z = z2 * speedRate;
        }
        al::getVelocityPtr(this)->x = velocity.x;
        al::getVelocityPtr(this)->z = velocity.z;
        bool isGround = al::isOnGround(this, 0);
        if (isGround) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePmFireBound");
            al::getVelocityPtr(this)->y = 30.0f;
            return;
        }
        bool isWall = al::isCollidedWall(this);
        if (!isWall) {
            bool isCeiling = al::isCollidedCeiling(this);
            if (isCeiling) al::getVelocityPtr(this)->y = 0.0f;
        } else {
            sead::Vector3f* vector3f2 = al::getCollidedWallPos(this);
            rp::reflectFireBall(this, *al::getCollidedWallNormal(this), *vector3f2);
        }
        if (mIsApplyGravity) {
            sead::Vector3f* vector3f3 = al::getVelocityPtr(this);
            vector.x = 0.0f;
            vector.y = -7.0f;
            vector.z = 0.0f;
            vector3f3->setAdd(*vector3f3, vector);
        }
    } else {
        al::startNerveAction(this, "Dead");
    }
}

void rp::reflectFireBall(al::LiveActor* actor, const sead::Vector3f& normal, const sead::Vector3f& pos)
{
    sead::Vector3f wallDir;
    sead::Vector3f vector2;
    sead::Vector3f up;
    sead::Vector3f vector;
    f32 x = normal.x;
    f32 y = normal.y;
    wallDir.z = normal.z;
    wallDir.x = x;
    wallDir.y = y;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    al::verticalizeVec(&wallDir, up, wallDir);
    if (!al::normalizeOrZero(&wallDir)) {
        sead::Vector3f* vector3f = &al::getVelocity(actor);
        f32 reflectSpeed = (wallDir.x * vector3f->x + wallDir.y * vector3f->y + wallDir.z * vector3f->z) * 2.0f;
        if (reflectSpeed < 0.0f) {
            sead::Vector3f* vector3f2 = al::getVelocityPtr(actor);
            vector.setMul(wallDir, -reflectSpeed);
            vector2 = vector;
            vector3f2->setAdd(*vector3f2, vector2);
            al::startHitReaction(actor, "WallBound", (sead::Vector3f*)&pos);
            al::startSeByName(&((al::IUseAudioKeeper&)*actor), "SePmFireBound");
        }
    }
}
