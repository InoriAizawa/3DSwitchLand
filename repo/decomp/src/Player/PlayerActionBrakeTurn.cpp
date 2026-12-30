#include "Player/PlayerActionBrakeTurn.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGravityAdd.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionBrakeTurn::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    bool isOnGround = collision->isOnGround();
    PlayerCollision* collision2 = mParts->mCollision;
    if (!isOnGround) {
        collision2->moveInAir();
        return;
    }
    collision2->moveOnGround();
}

void PlayerActionBrakeTurn::setup()
{
    sead::Matrix34f turnMtx;
    sead::Matrix34f matrix;
    sead::Vector3f turnAxis;
    s32 animName[2];
    sead::Quatf turnQuat;
    clearMatrix(&matrix);
    turnAxis.x = 0.0f;
    turnAxis.y = 1.0f;
    turnAxis.z = 0.0f;
    makeQuat(&turnQuat, &turnAxis, 3.1415927f);
    makeRotation(&turnMtx, &turnQuat);
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &turnMtx);
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("Turn");
    animator->startAnim((*(sead::SafeString*)animName));
}

void PlayerActionBrakeTurn::end()
{
    sead::Vector3f backDir;
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &sIdentityMatrix34);
    IUsePlayerAnimator* animator = mParts->mAnimator;
    PlayerProperty* property = (PlayerProperty*)animator->isAnimEnd();
    if (property) {
        PlayerProperty* property2 = mParts->mProperty;
        f32 x9 = -property2->mFrontVec.y;
        f32 x10 = -property2->mFrontVec.z;
        backDir.x = -property2->mFrontVec.x;
        backDir.y = x9;
        backDir.z = x10;
        property = mParts->mProperty;
        property->setFrontVec(backDir);
    }
}

PlayerActionBrakeTurn::PlayerActionBrakeTurn(PlayerActionParts* parts)
{
    mParts = parts;
}

void PlayerActionBrakeTurn::move()
{
    rp::addPlayerGravity(mParts->mProperty);
}

void clearMatrix(sead::Matrix34f* out)
{
    out->m[0][0] = 0.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 0.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 0.0f;
    out->m[2][3] = 0.0f;
}
