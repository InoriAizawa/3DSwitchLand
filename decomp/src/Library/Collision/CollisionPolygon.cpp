#include "Library/Collision/CollisionPolygon.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

// Box type 0 holds what came in, 1 what goes out.
s32 al::StreetPassSystem::getMessageNum(s32 boxType)
{
    nn::cec::MessageBox* messageBox = mMessageBox;
    return boxType == 0 ? messageBox->mInboxInfo.mMessageNum : messageBox->mOutboxInfo.mMessageNum;
}

bool rp::isTrampleSensor(al::HitSensor* attacker, al::HitSensor* target)
{
    sead::Vector3f difference;
    sead::Vector3f moveDirection;
    sead::Vector3f direction;
    s32 isTrample;
    difference.setSub(attacker->mPosition, target->mPosition);
    direction = difference;
    sead::Vector3f* gravity = &al::getGravity(target->mParentActor);
    f32 upX = -gravity->x;
    f32 upY = -gravity->y;
    f32 upZ = -gravity->z;
    al::normalize(&direction);
    if (direction.x * upX + direction.y * upY + direction.z * upZ >= 0.34202015f) {
        al::tryNormalize(&moveDirection, al::getVelocity(attacker->mParentActor));
        f32 upSpeed = upX * moveDirection.x + upY * moveDirection.y + upZ * moveDirection.z;
        if (!(direction.y < 0.0f)) {
            f32 absUpSpeed = upSpeed;
            if (!(absUpSpeed > 0.0f)) absUpSpeed = -absUpSpeed;
            if (!al::isNearZero(absUpSpeed, 0.001f) && !al::isNearZero(upSpeed - 1.0f, 0.001f)) {
                isTrample = 1;
                return isTrample;
            }
        }
    }
    isTrample = 0;
    return isTrample;
}

bool al::isWallPolygon(const sead::Vector3f& normal, const sead::Vector3f& gravity)
{
    s32 isWall;
    if (!al::isNearZero(normal, 0.001f)) {
        f32 normalDotGravity = normal.x * gravity.x + normal.y * gravity.y + normal.z * gravity.z;
        if (!(normalDotGravity > 0.0f)) normalDotGravity = -normalDotGravity;
        if (normalDotGravity < 0.34202015f) {
            isWall = 1;
            return isWall;
        }
    }
    isWall = 0;
    return isWall;
}

bool al::isFloorPolygon(const sead::Vector3f& normal, const sead::Vector3f& gravity)
{
    if (!al::isNearZero(normal, 0.001f)) {
        f32 normalDotGravity = normal.x * gravity.x + normal.y * gravity.y + normal.z * gravity.z;
        f32 absDot = normalDotGravity;
        if (!(normalDotGravity > 0.0f)) absDot = -absDot;
        if (absDot >= 0.34202015f && normalDotGravity < 0.0f) return true;
    }
    return false;
}
