#include "Boss/BunbunStateBattleExeDown.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunBattleParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Demo/DemoCamera.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemCountUpTimer.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/ChangeCover.hpp"
#include "Layout/PaneMovement.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/ColliderCheckPos.hpp"
#include "Library/Collision/CollisionUtil.hpp"
#include "Library/Controller/PadShaken.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/HitSensor/SensorMsg60.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Input/PadAcceleration.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunStateBattleNrvDie.hpp"
#include "Library/Nerve/BunbunStateBattleNrvDiePressDown.hpp"
#include "Library/Nerve/BunbunStateBattleNrvKouraAttack.hpp"
#include "Library/Nerve/BunbunStateBattleNrvPressDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__LayoutAppearWaitNrvEnd.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/Barrel.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/LiftGeyser.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

// Lying on the floor after a hit: next comes the shell attack, or the end if no life is left.
void BunbunStateBattle::exeDown()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        BunbunStateSpinAttack* stateSpinAttack = mStateSpinAttack;
        if (!stateSpinAttack->mIsDead) stateSpinAttack->kill();
    }
    al::ActorParamMove* stopMove = mParam->mStopMove;
    rp::walkAndTurnToPlayer(mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)this, 0x19) || !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvPressDown) || !mIsSecondRound || mLife > 0) {
        if (!al::isActionEnd(mBunbun)) return;
        if (mLife > 0) {
            al::setNerve((al::LiveActor*)this, &sBunbunStateBattleNrvKouraAttack);
            return;
        }
        if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvPressDown)) {
            al::setNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDie);
            return;
        }
    }
    al::setNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDiePressDown);
}

void PhotoLayout::updateMovement()
{
    sead::Vector3f accel;
    s32 nextNoShakeStep;
    if (!mIsStopMovement) {
        if (!mIsIgnoreAccel) {
            sead::Vector3f* padAccel = al::getPadAcceleration(0);
            f32 x5 = padAccel->x;
            f32 y = padAccel->y;
            s32 isShake = 0;
            accel.z = padAccel->z;
            accel.x = x5;
            accel.y = y;
            bool isPadShaken = al::isPadShaken(isShake, 0.4f);
            s32 noShakeStep = mNoShakeStep;
            if (!isPadShaken) {
                nextNoShakeStep = noShakeStep + 1;
            } else {
                if (noShakeStep > 8) isShake = 1;
                nextNoShakeStep = 0;
            }
            mNoShakeStep = nextNoShakeStep;
            for (s32 i = 0; mPaneMovementNum > i; i++) {
                PaneMovement* paneMovements = mPaneMovements[i];
                if (paneMovements) {
                    paneMovements->applyAccel(accel);
                    if (isShake != 0) {
                        PaneMovement* paneMovements2 = mPaneMovements[i];
                        paneMovements2->shake();
                    }
                    mPaneMovements[i]->updateNerve();
                }
            }
        } else {
            for (s32 j = 0; mPaneMovementNum > j; j++) {
                mPaneMovements[j]->updateNerve();
            }
        }
    }
}

void Barrel::rotateByRolling(bool isOnGround)
{
    sead::Vector3f moment;
    sead::Vector3f up;
    sead::Vector3f velocityCopy;
    sead::Vector3f velocity;
    f32 z;
    moment = *&sead::Vector3f::zero;
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x5 = -gravity->y;
    f32 x6 = -gravity->z;
    up.x = -gravity->x;
    up.y = x5;
    up.z = x6;
    if (isOnGround) {
        sead::Vector3f* groundNormal = &al::getOnGroundNormal(this, 0);
        f32 x9 = groundNormal->x;
        z = groundNormal->z;
        up.y = groundNormal->y;
        up.x = x9;
        up.z = z;
    }
    f32 radius = al::getSensorRadius(this);
    velocity.setMul(al::getVelocity(this), 1.0f);
    velocityCopy = velocity;
    al::calcMomentRollBall(&moment, velocityCopy, up, radius);
    sead::Quatf* quat = al::getQuatPtr(this);
    al::rotateQuatMoment(quat, *quat, moment);
}

void Barrel::controlRolling(bool isOnGround)
{
    s32 b50[12];
    al::Collider* collider = mCollider;
    if (0.0f <= collider->mWallDepth && (collider->mFlags & 16) != 0) {
        collider->mWallHitInfo.calcFixVectorNormal((sead::Vector3f*)b50, NULL);
        sead::Vector3f* wallVelocity = &al::getVelocity(this);
        f32 wallNormalX = field<f32>(b50, 0x0);
        f32 wallNormalY = field<f32>(b50, 0x4);
        f32 wallNormalZ = field<f32>(b50, 0x8);
        if (0.0f > wallVelocity->x * wallNormalX + wallVelocity->y * wallNormalY + wallVelocity->z * wallNormalZ) {
            field<f32>(b50, 0x10) = wallNormalX;
            field<f32>(b50, 0x14) = wallNormalY;
            field<f32>(b50, 0x18) = wallNormalZ;
            al::verticalizeVec((sead::Vector3f*)((s32)b50 + 16), al::getGravity(this), *(sead::Vector3f*)((s32)b50 + 16));
            bool isZeroNormal = al::normalizeOrZero((sead::Vector3f*)((s32)b50 + 16));
            if (!isZeroNormal) {
                sead::Vector3f* reboundVelocity = &al::getVelocity(this);
                s32 velocityX = bits(reboundVelocity->x);
                s32 velocityY = bits(reboundVelocity->y);
                field<s32>(b50, 0x24) = bits(reboundVelocity->z);
                field<s32>(b50, 0x1C) = velocityX;
                field<s32>(b50, 0x20) = velocityY;
                al::reboundVecRestrict((sead::Vector3f*)((s32)b50 + 0x1C), *(sead::Vector3f*)((s32)b50 + 16), 1.0f, 0.0f);
                ((sead::Vector3f*)((s32)b50 + 0x1C))->setMul(*(sead::Vector3f*)((s32)b50 + 0x1C), 0.92f);
                al::setVelocity(this, *(sead::Vector3f*)((s32)b50 + 0x1C));
                return;
            }
        }
    }
    sead::Vector3f* gravity = &al::getGravity(this);
    al::verticalizeVec((sead::Vector3f*)((s32)b50 + 0x18), *gravity, al::getVelocity(this));
    sead::Vector3f* velocity = &al::getVelocity(this);
    s32 velocityX2 = bits(velocity->x);
    s32 velocityY2 = bits(velocity->y);
    field<s32>(b50, 0x10) = bits(velocity->z);
    field<s32>(b50, 0x8) = velocityX2;
    field<s32>(b50, 0xC) = velocityY2;
    al::parallelizeVec((sead::Vector3f*)((s32)b50 + 8), *gravity, al::getVelocity(this));
    ((sead::Vector3f*)((s32)b50 + 8))->setMul(*(sead::Vector3f*)((s32)b50 + 8), isOnGround ? 0.7f : 1.0f);
    ((sead::Vector3f*)((s32)b50 + 8))->setAdd(*(sead::Vector3f*)((s32)b50 + 8), *(sead::Vector3f*)((s32)b50 + 0x18));
    al::setVelocity(this, *(sead::Vector3f*)((s32)b50 + 8));
    if (!isOnGround) {
        al::scaleVelocity(this, 1.0f);
        al::addVelocityToGravity(this, 1.5f);
        return;
    }
    ((sead::Vector3f*)((s32)b50 + 0xC))->setMul(al::getGravity(this), 1.0f);
    copy<3>(b50, (void*)((s32)b50 + 0xC));
    al::verticalizeVec((sead::Vector3f*)b50, al::getOnGroundNormal(this, 0), *(sead::Vector3f*)b50);
    al::addVelocityLimit(this, *(sead::Vector3f*)b50, mSpeed);
}

f32 al::getRandom()
{
    return sGlobalRandom->getF32();
}

void DemoSceneObjHolder::startCut(s32 cut)
{
    for (s32 i = 0; mActorNum > i; i++) {
        DemoSceneObj* actors = mActors[i];
        if (actors) actors->startCut(cut);
    }
}

bool DemoSceneObjHolder::isCameraEnd(s32 index)
{
    DemoCamera* camera = mCamera;
    if (!camera) return (s32)camera;
    return camera->isCutEnd(index);
}

void ChangeCover::updatePos(bool isInterpolate)
{
    s32 positions[12];
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    field<f32>(positions, 0x0) = 0.0f;
    field<f32>(positions, 0x4) = 100.0f;
    field<f32>(positions, 0x8) = 0.0f;
    ((sead::Vector3f*)((s32)positions + 32))->setAdd(*playerPos, *(sead::Vector3f*)positions);
    f32 x5 = field<f32>(positions, 0x20);
    f32 targetY = field<f32>(positions, 0x24);
    f32 x6 = field<f32>(positions, 0x28);
    bool v = rp::isPlayerOnGround();
    if (!v) targetY = mPlayerPos.y;
    mPlayerPos.x = x5;
    mPlayerPos.y = al::lerpValue(isInterpolate ? 0.1f : 1.0f, mPlayerPos.y, targetY);
    mPlayerPos.z = x6;
    al::calcLayoutPosFromWorldPos((sead::Vector2f*)((s32)positions + 0x18), mPlayerPos);
    copy<2>(positions, (void*)((s32)positions + 0x18));
    field<f32>(positions, 0x8) = 0.0f;
    al::setLayoutTrans(this, *(sead::Vector3f*)positions);
    al::setLayoutScale(this, mScale);
}

void rp::startMissBgm()
{
    const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("\203\176\203\130" /* ミス */))->cstr();
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mBgmPlayer->startBgm(p);
}

void ScreenColorFade::start(s32 delayFrameNum, s32 fadeFrameNum, const sead::Color4f& color, f32 alphaMax)
{
    mDelayFrameNum = delayFrameNum;
    mFadeFrameNum = fadeFrameNum;
    mFrame = 0;
    mAlphaMax = alphaMax;
    f32 g = color.g;
    f32 b = color.b;
    f32 a = color.a;
    mColor.r = color.r;
    mColor.g = g;
    mColor.b = b;
    mColor.a = a;
}

void al::invalidateCameraWave()
{
    al::getCameraDirector()->mWaver->mIsEnable = false;
}

void LiftGeyser::updateHit(bool isPush)
{
    sead::Vector3f hitPos;
    al::HitSensor* hitSensor2;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    hitSensor2 = NULL;
    vector.setMul(mUpDir, mHeight);
    arrow = vector;
    if (!al::getFirstSensorOnArrow(&hitPos, &hitSensor2, al::getTrans(this), arrow, NULL, NULL)) {
        if (mIsHit) {
            al::tryStartAction(this, "Emit");
            mIsHit = false;
        }
    } else {
        if (isPush) {
            al::HitSensor* hitSensor = al::getHitSensor(this, "Body");
            al::sendMsg60(hitSensor2, hitSensor);
        }
        sead::Vector3f* trans = &al::getTrans(this);
        f32 diffX = hitPos.x - trans->x;
        f32 diffY = hitPos.y - trans->y;
        f32 diffZ = hitPos.z - trans->z;
        mHeight = __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);
        if (!mIsHit) {
            al::tryStartAction(this, "Hit");
            mIsHit = true;
        }
    }
}

void BrosWeaponHolder::killWeapons()
{
    al::LiveActor** weapons = mWeapons;
    while (weapons != &mWeapons[mWeaponNum]) {
        if (!(*weapons)->mFlags.mIsDead) {
            al::LiveActor* weapons2 = *weapons;
            weapons2->kill();
        }
        weapons = &weapons[1];
    }
}

bool rp::isEndItemPopUp(al::LiveActor* actor)
{
    s32 v3;
    if (al::isGreaterEqualStep(actor, 8)) {
        sead::Vector3f* vector3f = &al::getVelocity(actor);
        if (vector3f->y < 1.0f) {
            v3 = 1;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

void rp::startItemWait(al::LiveActor* actor, const char* actionName)
{
    al::setVelocityZero(actor);
    al::offCollide(actor);
    al::invalidateDrawClipping(actor);
    al::validateClipping(actor);
    al::validateHitSensors(actor);
    al::tryStartAction(actor, actionName);
}

void al::LayoutAppearWait::end()
{
    al::setNerve((al::LiveActor*)this, &sLayoutAppearWaitNrvEnd);
}

s32 al::getCurrentKeyArg2(al::KeyPoseKeeper* keyPoseKeeper)
{
    s32 arg2;
    arg2 = -1;
    al::KeyPose* currentKeyPose = keyPoseKeeper->getCurrentKeyPose();
    al::tryGetArg2(&arg2, *currentKeyPose->mPlacementInfo);
    s32 result = arg2;
    if (result < 0) result = -1;
    return result;
}

bool rp::tryAppearCountUpTimerAtStep7(al::LiveActor* actor)
{
    bool isAppeared = al::isStep(actor, 7);
    if (isAppeared) {
        sead::Vector3f* trans = &al::getTrans(actor);
        sead::Quatf* quat = &al::getQuat(actor);
        ItemCountUpTimer* countUpTimer = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpTimer(actor);
        al::updatePoseQuat(countUpTimer, *quat);
        al::setTrans(countUpTimer, *trans);
        countUpTimer->appear();
        isAppeared = true;
    }
    return isAppeared;
}

bool rp::isNearPlayerTrans(al::LiveActor* actor, f32 distance)
{
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    sead::Vector3f* trans = &al::getTrans(actor);
    f32 diffX = playerTrans->x - trans->x;
    f32 diffY = playerTrans->y - trans->y;
    f32 diffZ = playerTrans->z - trans->z;
    return diffX * diffX + diffY * diffY + diffZ * diffZ < distance * distance ? 1 : 0;
}

void rp::appearPopCoinAbove(al::LiveActor* actor)
{
    sead::Vector3f up;
    sead::Vector3f* trans = &al::getTrans(actor);
    sead::Vector3f* gravity = &al::getGravity(actor);
    f32 x5 = -gravity->z;
    f32 x6 = -gravity->y;
    up.x = -gravity->x;
    up.y = x6;
    up.z = x5;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor))->appearPopUp(*trans, up, false);
}
