#include "Player/PlayerModelHideRequest.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sound/Se.hpp"
#include "Math/Vector.hpp"
#include "Player/IUsePlayerInputFrame.hpp"
#include "Player/IUsePlayerSilhouetteHide.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerDamageJudgeDamage.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerUpperPunchStart.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerBindPuppet::setVelocity(const sead::Vector3f& velocity)
{
    PlayerProperty* property = mProperty;
    property->mVelocity.x = velocity.x;
    property->mVelocity.y = velocity.y;
    property->mVelocity.z = velocity.z;
}

void PlayerBindPuppet::hideSilhouette()
{
    IUsePlayerSilhouetteHide* silhouetteHolder = mSilhouetteHolder;
    silhouetteHolder->hideSilhouette();
}

void PlayerBindPuppet::showSilhouette()
{
    IUsePlayerSilhouetteHide* silhouetteHolder = mSilhouetteHolder;
    silhouetteHolder->showSilhouette();
}

void PlayerBindPuppet::setBindEndParam(PlayerBindEndParam* param)
{
    mBindEndParam = param;
}

void PlayerBindPuppet::requestBindEndSquat()
{
    mIsBindEndSquat = true;
}

IUsePlayerInputFrame* PlayerBindPuppet::getInputTriggerResetter()
{
    return mInputTriggerResetter;
}

void PlayerBindPuppet::updateTouchDamageFloor()
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollisionHitIterator playerCollisionHitIterator;
    mIsTouchDamageFloor = false;
    playerCollisionHit.mNormal.x = 0.0f;
    playerCollisionHit.mNormal.y = 0.0f;
    playerCollisionHit.mNormal.z = 0.0f;
    playerCollisionHit.mFloorCode = 0;
    playerCollisionHit.mWallCode = 0;
    playerCollisionHit.mSoundCode = 0;
    playerCollisionHit.mCollisionParts = NULL;
    playerCollisionHitIterator.init(mCollision);
    if (!playerCollisionHitIterator.isEnd()) {
        for (;;) {
            if (playerCollisionHitIterator.isCollided()) {
                playerCollisionHitIterator.get(&playerCollisionHit);
                s32 floorCode = playerCollisionHit.mFloorCode;
                if (floorCode == 2 || floorCode == 3) break;
            }
            playerCollisionHitIterator.next();
            if (playerCollisionHitIterator.isEnd()) return;
        }
        mIsTouchDamageFloor = true;
    }
}

void PlayerBindPuppet::validateAttack()
{
    PlayerAttack* attack = mAttack;
    attack->validate();
}

void PlayerBindPuppet::requestBindEndNormal()
{
    mIsBindEndNormal = true;
}

void PlayerBindPuppet::enableWearBox()
{
    PlayerWearBox* wearBox = mWearBox;
    wearBox->enableWear();
}

void PlayerBindPuppet::endBind()
{
    PlayerModelHideRequest* modelHideRequest = mModelHideRequest;
    if (vcall<s32>(modelHideRequest, 0x8) != 0) {
        PlayerModelHideRequest* modelHideRequest2 = mModelHideRequest;
        vcall<void>(modelHideRequest2, 0x0);
    }
    IUsePlayerSilhouetteHide* silhouetteHolder = mSilhouetteHolder;
    if (silhouetteHolder->isHideSilhouette()) {
        IUsePlayerSilhouetteHide* silhouetteHolder2 = mSilhouetteHolder;
        silhouetteHolder2->showSilhouette();
    }
    rp::validatePlayerItemGet(mPlayerSensor);
    rp::sendMsgBindEnd(mPlayerSensor, mBindSensor);
    mBindSensor = NULL;
    mPlayerSensor = NULL;
}

void PlayerBindPuppet::hideModel()
{
    PlayerModelHideRequest* modelHideRequest = mModelHideRequest;
    vcall<void>(modelHideRequest, 0x4);
}

void PlayerBindPuppet::showModel()
{
    PlayerModelHideRequest* modelHideRequest = mModelHideRequest;
    vcall<void>(modelHideRequest, 0x0);
}

void PlayerBindPuppet::startBind(al::HitSensor* bindSensor, al::HitSensor* playerSensor)
{
    mBindSensor = bindSensor;
    mPlayerSensor = playerSensor;
}

void PlayerBindPuppet::setTrans(const sead::Vector3f& trans)
{
    PlayerProperty* property = mProperty;
    property->mPosition.x = trans.x;
    property->mPosition.y = trans.y;
    property->mPosition.z = trans.z;
}

PlayerBindPuppet::PlayerBindPuppet(PlayerProperty* property, PlayerSound* sound, IUsePlayerAnimator* animator, PlayerDamageJudge* damageJudge, PlayerModelHideRequest* modelHideRequest, IUsePlayerSilhouetteHide* silhouetteHolder, PlayerInput* input, PlayerCollision* collision, PlayerAttack* attack, IUsePlayerInputFrame* a10, PlayerWearBox* a11)
{
    mProperty = property;
    mSound = sound;
    mAnimator = animator;
    mDamageJudge = damageJudge;
    mModelHideRequest = modelHideRequest;
    mSilhouetteHolder = silhouetteHolder;
    mInput = input;
    mCollision = collision;
    mAttack = attack;
    mInputTriggerResetter = a10;
    mWearBox = a11;
    mBindSensor = NULL;
    mPlayerSensor = NULL;
    mBindEndParam = NULL;
    mIsBindEndNormal = false;
    mIsBindEndSquat = false;
    mIsTouchDamageFloor = false;
}

void PlayerBindPuppet::damage()
{
    mDamageJudge->damage();
}

void rp::sendMsgBindEnd(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    parentActor->receiveMsg(0x39, sender, receiver);
}

void PlayerBindPuppet::validateItemGet()
{
    rp::validatePlayerItemGet(mPlayerSensor);
}

void rp::validatePlayerItemGet(al::HitSensor* playerSensor)
{
    field<u8>(playerSensor->mParentActor, 0x13A) = 1;
}

void PlayerBindPuppet::setUp(const sead::Vector3f& up)
{
    mProperty->setUpVec(up);
}

void PlayerProperty::setUpVec(const sead::Vector3f& a1)
{
    f32 x = a1.x;
    f32 y = a1.y;
    mUpVec.z = a1.z;
    mUpVec.x = x;
    mUpVec.y = y;
}

void PlayerBindPuppet::setFront(const sead::Vector3f& front)
{
    mProperty->setFrontVec(front);
}

void PlayerBindPuppet::invalidateItemGet()
{
    field<u8>(mPlayerSensor->mParentActor, 0x13A) = 0;
}

void PlayerBindPuppet::startUpperPunchTimer(s32 frameNum)
{
    rp::startPlayerUpperPunchTimer(mPlayerSensor, frameNum);
}

PlayerCollision* PlayerBindPuppet::getCollision()
{
    return mCollision;
}

sead::Vector3f& PlayerBindPuppet::getFront()
{
    return mProperty->mFrontVec;
}

sead::Vector3f& PlayerBindPuppet::getVelocity()
{
    return mProperty->mVelocity;
}

bool PlayerBindPuppet::isActionEnd()
{
    IUsePlayerAnimator* animator = mAnimator;
    return animator->isAnimEnd();
}

void PlayerBindPuppet::startAction(const sead::SafeString& actionName)
{
    IUsePlayerAnimator* animator = mAnimator;
    animator->startAnim(actionName);
}

void PlayerBindPuppet::setAnimRate(f32 rate)
{
    mAnimator->setAnimRate(rate);
}

f32 PlayerBindPuppet::getAnimFrame()
{
    IUsePlayerAnimator* animator = mAnimator;
    return animator->getAnimFrame();
}

f32 PlayerBindPuppet::getAnimFrameMax()
{
    IUsePlayerAnimator* animator = mAnimator;
    return animator->getAnimFrameMax();
}

al::Se* PlayerBindPuppet::startSe(const sead::SafeString& name)
{
    PlayerSound* sound = mSound;
    return sound->startSe(name);
}

PlayerInput* PlayerBindPuppet::getInput()
{
    return mInput;
}

sead::Vector3f& PlayerBindPuppet::getTrans()
{
    return mProperty->mPosition;
}

sead::Vector3f& PlayerBindPuppet::getUp()
{
    return mProperty->mUpVec;
}

bool PlayerBindPuppet::isActionPlaying(const sead::SafeString& actionName)
{
    IUsePlayerAnimator* animator = mAnimator;
    return animator->isAnim(actionName);
}
