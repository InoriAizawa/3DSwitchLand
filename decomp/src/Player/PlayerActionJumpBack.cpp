#include "Player/PlayerActionJumpBack.hpp"

#include "Library/Math/MomentRollBall.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSquat_4.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Player/PlayerSound.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionJumpBack::setup()
{
    sead::Vector3f vector3;
    s32 string3[2];
    s32 string2[2];
    sead::Vector3f vector2;
    sead::Vector3f backVelocity;
    sead::Vector3f addVelocity;
    sead::Vector3f backDir;
    s32 string[2];
    sead::Vector3f vector;
    f32 y;
    f32 z;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerActionSquat_4* jumpCharge = mJumpCharge;
    if (jumpCharge && bits(jumpCharge->getJumpCharge()) == 0x3F800000) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("JumpBackHigh");
        animator->startAnim((*(sead::SafeString*)string));
        sead::Vector3f* vector3f = &mParts->mProperty->mOppositeGravity;
        vector.setMul(*vector3f, playerConst->getJumpBackHighUpSpeed());
        addVelocity = vector;
    } else {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString("JumpBack");
        animator2->startAnim((*(sead::SafeString*)string2));
        sead::Vector3f* vector3f2 = &mParts->mProperty->mOppositeGravity;
        vector2.setMul(*vector3f2, playerConst->getJumpBackUpSpeed());
        addVelocity = vector2;
        PlayerSound* sound = mParts->mSound;
        new (((sead::SafeString*)string3)) sead::SafeString("SePvJumpSquat");
        sound->startSe((*(sead::SafeString*)string3));
    }
    PlayerProperty* property = mParts->mProperty;
    f32 backY = -property->mFrontVec.y;
    f32 backZ = -property->mFrontVec.z;
    backDir.x = -property->mFrontVec.x;
    backDir.y = backY;
    backDir.z = backZ;
    vector3.setMul(backDir, playerConst->getJumpBackBackSpeed());
    y = vector3.y;
    z = vector3.z;
    backVelocity.x = vector3.x;
    backVelocity.y = y;
    backVelocity.z = z;
    addVelocity.setAdd(addVelocity, backVelocity);
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    velocity->setAdd(*velocity, addVelocity);
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
    PlayerCollision* collision = mParts->mCollision;
    collision->takeOverGroundVelocity();
    PlayerActionAir::setup();
}

void PlayerActionJumpBack::move()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerActionAir::move();
    PlayerTrigger* trigger = mTrigger;
    if (trigger) {
        trigger = (PlayerTrigger*)trigger->isOn(cPlayerSensorTrigger_Trample);
        if (trigger) {
            PlayerProperty* property = mParts->mProperty;
            al::parallelizeVec(&vector, property->mOppositeGravity, property->mVelocity);
            sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
            vector3f->setSub(*vector3f, vector);
            PlayerProperty* property2 = mParts->mProperty;
            PlayerConst* playerConst = rp::getPlayerConst();
            vector2.setMul(property2->mOppositeGravity, playerConst->getJumpBackTrampleSpeed());
            vector3 = vector2;
            trigger = (PlayerTrigger*)&property2->mVelocity;
            ((sead::Vector3f*)trigger)->setAdd(property2->mVelocity, vector3);
        }
    }
}

void PlayerActionJumpBack::end()
{
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
    PlayerActionAir::end();
}

PlayerActionJumpBack::PlayerActionJumpBack(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerTrigger* trigger, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerActionSquat_4* jumpCharge)
    : PlayerActionAir(parts, flag)
{
    mTrigger = trigger;
    mIsInvalidTurn = true;
    mCollisionSizeChanger = collisionSizeChanger;
    mJumpCharge = jumpCharge;
}

f32 PlayerActionJumpBack::getGravityAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getJumpBackGravityAccel();
}
