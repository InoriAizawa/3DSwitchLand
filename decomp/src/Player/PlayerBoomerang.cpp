#include "Player/IUseEffectKeeper.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollidedCeilingSensor.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Collision/CollidedWallUtil.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/HitSensor/SensorPlayerOnly.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/SensorMiddlePos.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/PlayerBoomerangNrvBrake.hpp"
#include "Library/Nerve/PlayerBoomerangNrvBrakeAbovePlayer.hpp"
#include "Library/Nerve/PlayerBoomerangNrvBreak.hpp"
#include "Library/Nerve/PlayerBoomerangNrvBurn.hpp"
#include "Library/Nerve/PlayerBoomerangNrvLoseSight.hpp"
#include "Library/Nerve/PlayerBoomerangNrvLoseSightAbovePlayer.hpp"
#include "Library/Nerve/PlayerBoomerangNrvReturn.hpp"
#include "Library/Nerve/PlayerBoomerangNrvReturnAbovePlayer.hpp"
#include "Library/Nerve/PlayerBoomerangNrvSpin.hpp"
#include "Library/Nerve/PlayerBoomerangNrvStop.hpp"
#include "Library/Nerve/PlayerBoomerangNrvStopAbovePlayer.hpp"
#include "Library/Nerve/PlayerBoomerangNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerBoomerang.hpp"
#include "Player/PlayerBoomerangGravity.hpp"
#include "Player/PlayerBoomerangParam.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool PlayerBoomerang::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsgPlayerBoomerangBreak(msg)) {
        if (al::isSensorName(self, "Body")) {
            bool v2 = isFlying();
            if (v2) {
                if (!al::isMsg50(msg) && !al::isMsgPlayerFireBallAttack(msg)) {
                    if (!al::isMsgGororiAttack(msg)) return false;
                    goto L23;
                }
                al::setNerve(this, &sPlayerBoomerangNrvBurn);
                v2 = true;
            }
            return v2;
        }
        return false;
    }
L23:;
    al::setVelocityZero(this);
    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
    al::hideModel(this);
    al::tryStartAction(this, "Normal");
    al::setNerve(this, &sPlayerBoomerangNrvBreak);
    return true;
}

void PlayerBoomerangNrvReturn::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeReturn();
}

void PlayerBoomerang::exeReturn()
{
    sead::Vector3f velocity;
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    if (!isNearHost()) {
        sead::Vector3f* hostTrans = &al::getTrans(mHost);
        al::turnToTarget(this, *hostTrans, *mParam->mTurnDegreeMax);
        f32 returnSpeed = mReturnSpeed + *mParam->mReturnPower;
        mReturnSpeed = returnSpeed;
        f32 throwSpeed = mThrowSpeed;
        if (returnSpeed < 0.0f) {
            returnSpeed = 0.0f;
        } else if (returnSpeed > throwSpeed) {
            returnSpeed = throwSpeed;
        }
        mReturnSpeed = returnSpeed;
        al::calcFrontDir(&frontDir, this);
        vector.setMul(frontDir, mReturnSpeed);
        velocity = vector;
        al::setVelocity(this, velocity);
        addGravityAbovePlayer();
        if (!breakAtWall() && al::isGreaterStep(this, 0xD2)) kill();
    } else {
        sead::Vector3f* playerPos = &rp::getPlayerTrans();
        f32 abovePlayerY = playerPos->y + *mParam->mAbovePlayerHeight;
        sead::Vector3f* trans = &al::getTrans(this);
        if (!(abovePlayerY < trans->y)) {
            al::setNerve(this, &sPlayerBoomerangNrvLoseSight);
            return;
        }
        al::setNerve(this, &sPlayerBoomerangNrvLoseSightAbovePlayer);
    }
}

void PlayerBoomerangNrvLoseSight::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeLoseSight();
}

void PlayerBoomerang::exeLoseSight()
{
    s32* loseSightStep2;
    s32 loseSightStep1;
    if (al::isFirstStep(this)) {
        mLoseSightCount++;
        al::calcFrontDirByQuat(&mMoveDir, this);
    }
    if (!breakAtWall()) {
        if (mLoseSightCount > 0) addGravityAbovePlayer();
        s32 loseSightCount = mLoseSightCount;
        if (loseSightCount == 1) {
            loseSightStep1 = *mParam->mLoseSightStep1;
        } else {
            if (loseSightCount == 2) {
                loseSightStep2 = mParam->mLoseSightStep2;
            } else {
                if (loseSightCount != 3) {
                    loseSightStep1 = 0;
                    goto L21;
                }
                loseSightStep2 = mParam->mLoseSightStep3;
            }
            loseSightStep1 = *loseSightStep2;
        }
    L21:;
        if (al::isGreaterEqualStep(this, loseSightStep1)) {
            sead::Vector3f* playerPos = &rp::getPlayerTrans();
            f32 abovePlayerY = playerPos->y + *mParam->mAbovePlayerHeight;
            sead::Vector3f* trans = &al::getTrans(this);
            if (!(abovePlayerY < trans->y)) {
                al::setNerve(this, &sPlayerBoomerangNrvBrake);
                return;
            }
            al::setNerve(this, &sPlayerBoomerangNrvBrakeAbovePlayer);
        }
    }
}

void PlayerBoomerangNrvStop::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeStop();
}

void PlayerBoomerang::exeStop()
{
    if (al::isFirstStep(this)) {
        al::getVelocityPtr(this)->x = 0.0f;
        al::getVelocityPtr(this)->z = 0.0f;
        if (mLoseSightCount >= 4) {
            al::setVelocityZero(this);
            al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
            al::hideModel(this);
            al::tryStartAction(this, "Normal");
            al::setNerve(this, &sPlayerBoomerangNrvBreak);
            return;
        }
    }
    if (!al::isGreaterStep(this, *mParam->mStopStep)) return;
    al::turnToTarget(this, al::getTrans(mHost), 180.0f);
    mReturnSpeed = 0.0f;
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    f32 abovePlayerY = playerPos->y + *mParam->mAbovePlayerHeight;
    sead::Vector3f* trans = &al::getTrans(this);
    if (!(abovePlayerY < trans->y)) {
        al::setNerve(this, &sPlayerBoomerangNrvReturn);
        return;
    }
    al::setNerve(this, &sPlayerBoomerangNrvReturnAbovePlayer);
}

void PlayerBoomerang::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorName(self, "Attack") && isFlying() && al::isSensorHeightNear(this, other, self, 24.0f)) {
        if (al::isSensorPlayerOnly(other) && isFlying() && (!al::isNerve(this, &sPlayerBoomerangNrvSpin) || !al::isLessStep(this, 0xA))) {
            catchByHost();
            return;
        }
        if (!al::sendMsgPlayerBoomerangBreak(other, self)) {
            al::sendMsg23(other, self);
            if (mReflectTimer > 0 || al::sendMsgPlayerBoomerangReflect(other, self) == 0) {
                if (al::sendMsgPlayerBoomerangAttack(other, self) == 0) return;
                s32 hitCount = mHitCount + 1;
                mHitCount = hitCount;
                if (hitCount > 4) {
                    rp::getOneUp(self->mPosition.x, self->mPosition.y, self->mPosition.z);
                    hitCount = mHitCount;
                }
                if (hitCount <= 2) return;
                s32 sePitch = hitCount - 2;
                if (sePitch < 0) {
                    sePitch = 0;
                } else if (sePitch > 3) {
                    sePitch = 3;
                }
                al::setSeParam(al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatEnemySequentially"), 0, (s16)sePitch);
                return;
            }
            if (al::isNerve(this, &sPlayerBoomerangNrvSpin)) {
                reflectSensor(self, other);
                return;
            }
            if (mIsReflectedBySensor && (al::isNerve(this, &sPlayerBoomerangNrvReturnAbovePlayer) || al::isNerve(this, &sPlayerBoomerangNrvReturn)) && al::isLessStep(this, 5)) return;
        }
        al::setVelocityZero(this);
        al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
        al::hideModel(this);
        al::tryStartAction(this, "Normal");
        al::setNerve(this, &sPlayerBoomerangNrvBreak);
    }
}

void PlayerBoomerangNrvBrake::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeBrake();
}

void PlayerBoomerang::exeBrake()
{
    sead::Vector3f velocity;
    sead::Vector3f brakeAccel;
    sead::Vector3f backDir;
    sead::Vector3f vector;
    f32 y;
    f32 brakePower = *mParam->mBrakePower;
    f32 x = -mMoveDir.z;
    f32 x2 = -mMoveDir.y;
    backDir.x = -mMoveDir.x;
    backDir.y = x2;
    backDir.z = x;
    vector.setMul(backDir, brakePower);
    brakeAccel = vector;
    al::addVelocity(this, brakeAccel);
    if (!reflectWall()) {
        sead::Vector3f* vector3f = &al::getVelocity(this);
        f32 x18 = vector3f->x;
        y = vector3f->y;
        velocity.z = vector3f->z;
        velocity.x = x18;
        velocity.y = y;
        velocity.y = 0.0f;
        if (isWallAhead()) {
            velocity.x = 0.0f;
            velocity.y = 0.0f;
            velocity.z = 0.0f;
        }
        if (mLoseSightCount > 0) addGravityAbovePlayer();
        if (al::isNearZero(velocity, 0.001f) || al::isReverseDirection(velocity, mMoveDir, 0.01f) || !isNearHost()) {
            sead::Vector3f* playerPos = &rp::getPlayerTrans();
            f32 abovePlayerY = playerPos->y + *mParam->mAbovePlayerHeight;
            sead::Vector3f* trans = &al::getTrans(this);
            if (!(abovePlayerY < trans->y)) {
                al::setNerve(this, &sPlayerBoomerangNrvStop);
                return;
            }
            al::setNerve(this, &sPlayerBoomerangNrvStopAbovePlayer);
        }
    }
}

bool PlayerBoomerang::reflectWall()
{
    sead::Vector3f up;
    sead::Vector3f wallNormal;
    bool v;
    if (mReflectTimer <= 0) {
        v = al::isCollidedWall_001DB554(this);
        if (!v) return v;
        sead::Vector3f* vector3f = al::getCollidedWallNormal(this);
        f32 x3 = vector3f->x;
        f32 y = vector3f->y;
        wallNormal.z = vector3f->z;
        wallNormal.x = x3;
        wallNormal.y = y;
        al::verticalizeVec(&wallNormal, al::getGravity(this), wallNormal);
        if (!al::normalizeOrZero(&wallNormal)) {
            sead::Vector3f* velocity = al::getVelocityPtr(this);
            v = al::reboundVecRestrict(velocity, wallNormal, *mParam->mReflectRate, 0.0f);
            if (!v) return v;
            sead::Vector3f* wallPos = al::getCollidedWallPos(this);
            sead::Vector3f* vector3f4 = &al::getGravity(this);
            f32 x28 = -vector3f4->y;
            f32 x29 = -vector3f4->z;
            up.x = -vector3f4->x;
            up.y = x28;
            up.z = x29;
            al::makeMtxFrontUpPos(&mWallHitEffectMtx, wallNormal, up, *wallPos);
            al::startHitReaction(this, "\224\275\216\313[\225\307\203\161\203\142\203\147]" /* 反射[壁ヒット] */);
            sead::Vector3f* vector3f5 = &al::getVelocity(this);
            f32 x42 = vector3f5->x;
            f32 y2 = vector3f5->y;
            mMoveDir.z = vector3f5->z;
            mMoveDir.x = x42;
            mMoveDir.y = y2;
            if (al::normalizeOrZero(&mMoveDir)) al::calcFrontDir(&mMoveDir, mHost);
            mReflectTimer = 3;
            al::HitSensor* collidedSensor = al::tryGetCollidedWallSensor(this);
            if (!collidedSensor) {
                collidedSensor = al::tryGetCollidedGroundSensor(this);
                if (!collidedSensor) {
                    collidedSensor = al::tryGetCollidedCeilingSensor(this);
                    if (!collidedSensor) return true;
                }
            }
            al::sendMsg21(collidedSensor, al::getHitSensor(this, "Attack"));
            return true;
        }
    }
    v = false;
    return v;
}

void PlayerBoomerang::reflectSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f frontDir;
    sead::Vector3f reflectDir;
    sead::Vector3f up;
    sead::Vector3f hitPos;
    f32 y;
    if (mReflectTimer <= 0) {
        sead::Vector3f* velocity = al::getVelocityPtr(this);
        velocity->x = -velocity->x;
        velocity->y = -velocity->y;
        velocity->z = -velocity->z;
        sead::Vector3f* vector3f2 = al::getVelocityPtr(this);
        vector3f2->setMul(*vector3f2, *mParam->mReflectRate);
        sead::Vector3f* vector3f3 = &al::getVelocity(this);
        f32 x16 = vector3f3->x;
        y = vector3f3->y;
        reflectDir.z = vector3f3->z;
        reflectDir.x = x16;
        reflectDir.y = y;
        if (al::normalizeOrZero(&reflectDir)) {
            al::calcFrontDir(&frontDir, this);
            reflectDir.x = -frontDir.x;
            reflectDir.y = -frontDir.y;
            reflectDir.z = -frontDir.z;
        }
        al::calcPosBetweenSensors(&hitPos, self, other, self->mRadius);
        sead::Vector3f* vector3f4 = &al::getGravity(this);
        f32 x33 = -vector3f4->y;
        f32 x34 = -vector3f4->z;
        up.x = -vector3f4->x;
        up.y = x33;
        up.z = x34;
        al::makeMtxFrontUpPos(&mWallHitEffectMtx, reflectDir, up, hitPos);
        al::startHitReaction(this, "\224\275\216\313[\203\132\203\223\203\124\201\133\223\226\202\275\202\350]" /* 反射[センサー当たり] */);
        sead::Vector3f* vector3f5 = &al::getVelocity(this);
        f32 x47 = vector3f5->x;
        f32 y2 = vector3f5->y;
        mMoveDir.z = vector3f5->z;
        mMoveDir.x = x47;
        mMoveDir.y = y2;
        if (al::normalizeOrZero(&mMoveDir)) al::calcFrontDir(&mMoveDir, mHost);
        mReflectTimer = 3;
        mIsReflectedBySensor = true;
    }
}

void PlayerBoomerang::init(const al::ActorInitInfo& info)
{
    const char* mtpAnimName;
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "PlayerBoomerang", NULL);
    void* p = operator new(0x48);
    if (p) {
        void* param = p;
        field<s32>(param, 0x0) = (s32)al::getActorParamF32(this, "\223\212\202\260\202\351\215\202\202\263" /* 投げる高さ */);
        field<s32>(param, 0x4) = (s32)al::getActorParamF32(this, "\203\165\203\214\201\133\203\114\213\255\202\263" /* ブレーキ強さ */);
        field<s32>(param, 0x8) = (s32)al::getActorParamF32(this, "\226\337\202\350\213\255\202\263" /* 戻り強さ */);
        field<s32>(param, 0xC) = (s32)al::getActorParamS32(this, "\222\133\223\137\222\342\216\176\216\236\212\324" /* 端点停止時間 */);
        field<s32>(param, 0x10) = (s32)al::getActorParamF32(this, "\221\254\223\170" /* 速度 */);
        field<s32>(param, 0x14) = (s32)al::getActorParamF32(this, "\223\236\222\102\213\227\227\243" /* 到達距離 */);
        field<s32>(param, 0x18) = (s32)al::getActorParamF32(this, "\217\144\227\315" /* 重力 */);
        field<s32>(param, 0x1C) = (s32)al::getActorParamF32(this, "\227\216\211\272\215\305\215\202\221\254\223\170" /* 落下最高速度 */);
        field<s32>(param, 0x20) = (s32)al::getActorParamF32(this, "\203\166\203\214\203\103\203\204\201\133\202\346\202\350\217\343\202\306\202\335\202\310\202\267\215\202\222\341\215\267" /* プレイヤーより上とみなす高低差 */);
        field<s32>(param, 0x24) = (s32)al::getActorParamF32(this, "\203\136\201\133\203\223\214\300\212\105\212\160\223\170" /* ターン限界角度 */);
        field<s32>(param, 0x28) = (s32)al::getActorParamS32(this, "\214\251\216\270\202\242\216\236\212\324[1\211\361\226\332]" /* 見失い時間[1回目] */);
        field<s32>(param, 0x2C) = (s32)al::getActorParamS32(this, "\214\251\216\270\202\242\216\236\212\324[2\211\361\226\332]" /* 見失い時間[2回目] */);
        field<s32>(param, 0x30) = (s32)al::getActorParamS32(this, "\214\251\216\270\202\242\216\236\212\324[3\211\361\226\332]" /* 見失い時間[3回目] */);
        field<s32>(param, 0x34) = (s32)al::getActorParamF32(this, "\224\275\216\313\227\246" /* 反射率 */);
        field<s32>(param, 0x38) = (s32)al::getActorParamS32(this, "\224\122\202\246\202\351\216\236\212\324" /* 燃える時間 */);
        field<s32>(param, 0x3C) = (s32)al::getActorParamF32(this, "\213\363\213\103\222\357\215\122[\224\122\202\246\216\236]" /* 空気抵抗[燃え時] */);
        field<s32>(param, 0x40) = (s32)al::getActorParamF32(this, "\217\325\223\313\214\270\221\254[\224\122\202\246\216\236]" /* 衝突減速[燃え時] */);
        p = param;
        field<s32>(param, 0x44) = (s32)al::getActorParamS32(this, "\211\363\202\352\202\275\214\343\202\314\203\103\203\223\203\136\201\133\203\157\203\213" /* 壊れた後のインターバル */);
    }
    mParam = (PlayerBoomerangParam*)p;
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "WallHit", &mWallHitEffectMtx);
    mColliderRadius = al::getColliderRadius(this);
    if (rp::isPlayerLuigi()) {
        mtpAnimName = "LuigiColor";
    } else {
        mtpAnimName = "MarioColor";
    }
    al::startMtpAnim(this, mtpAnimName);
    al::initNerve(this, &sPlayerBoomerangNrvWait, 0);
    makeActorDead();
}

void PlayerBoomerang::appear()
{
    al::LiveActor::appear();
    mLoseSightCount = 0;
    mHitCount = 0;
    mReflectTimer = -1;
    mIsReflectedBySensor = false;
    if (mFlags.mIsHideModel) al::showModel(this);
    al::validateHitSensors(this);
    al::setNerve(this, &sPlayerBoomerangNrvWait);
}

void PlayerBoomerang::catchByHost()
{
    al::offCollide(this);
    al::tryStartAction(this, "Normal");
    al::startHitReaction(this, "\203\114\203\203\203\142\203\140" /* キャッチ */);
    mLoseSightCount = 0;
    mHitCount = 0;
    al::setNerve(this, &sPlayerBoomerangNrvWait);
    kill();
}

void PlayerBoomerang::control()
{
    s32 reflectTimer = mReflectTimer;
    if (reflectTimer > 0) mReflectTimer = reflectTimer - 1;
    al::setEffectInWater(&((al::IUseEffectKeeper&)*this), al::isInWater(al::getTrans(this)));
    if (!isFlying()) return;
    hideNearCamera(al::getSensorRadius(this, "Body") * 2.0f);
}

void rp::breakPlayerBoomerang()
{
    al::LiveActor* playerActor = getPlayerActor();
    ((PlayerBoomerang*)field<s32>(field<s32>(playerActor, 0xE4), 0x4))->tryBreak();
}

bool PlayerBoomerang::tryBreak()
{
    bool v;
    if (mFlags.mIsDead) {
        v = false;
    } else {
        v = isFlying();
        if (v) {
            al::setVelocityZero(this);
            al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
            al::hideModel(this);
            al::tryStartAction(this, "Normal");
            al::setNerve(this, &sPlayerBoomerangNrvBreak);
            v = true;
        }
    }
    return v;
}

PlayerBoomerang::PlayerBoomerang()
    : al::LiveActor("\203\166\203\214\203\103\203\204\201\133\203\165\201\133\203\201\203\211\203\223" /* プレイヤーブーメラン */)
{
    mHost = NULL;
    mParam = NULL;
    mMoveDir = *&sead::Vector3f::ez;
    mThrowSpeed = 0.0f;
    mSpinStep = 0;
    mReturnSpeed = 0.0f;
    mLoseSightCount = 0;
    mReflectTimer = -1;
    mHitCount = 0;
    nn::math::MTX34Copy(&mWallHitEffectMtx, &sIdentityMatrix34);
    mColliderRadius = 0.0f;
    mIsReflectedBySensor = false;
}

void al::endEffectClipped(al::IUseEffectKeeper* user)
{
    user->getEffectKeeper()->endClipped();
}

s32 al::sendMsgPlayerBoomerangAttack(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x14, a2, a1);
}

s32 al::sendMsgPlayerBoomerangReflect(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x16, a2, a1);
}

void PlayerBoomerang::hideNearCamera(f32 distance)
{
    sead::Vector3f* trans = &al::getTrans(this);
    sead::Vector3f* cameraPos = al::getSceneCameraPos();
    f32 x = trans->x - cameraPos->x;
    f32 z = trans->z - cameraPos->z;
    bool isHideModel = mFlags.mIsHideModel;
    f32 y = trans->y - cameraPos->y;
    if (!(distance > __builtin_sqrtf(x * x + y * y + z * z))) {
        if (!isHideModel) return;
        al::showModel(this);
        al::endEffectClipped(this);
    } else {
        if (isHideModel) return;
        al::hideModel(this);
        al::startEffectClipped(this);
    }
}

void al::startEffectClipped(al::IUseEffectKeeper* user)
{
    user->getEffectKeeper()->startClipped();
}

bool PlayerBoomerang::isFlying()
{
    bool v9;
    if (!al::isNerve(this, &sPlayerBoomerangNrvSpin) && !al::isNerve(this, &sPlayerBoomerangNrvBrake) && !al::isNerve(this, &sPlayerBoomerangNrvStop) && !al::isNerve(this, &sPlayerBoomerangNrvReturn) && !al::isNerve(this, &sPlayerBoomerangNrvLoseSight) && !al::isNerve(this, &sPlayerBoomerangNrvBrakeAbovePlayer) && !al::isNerve(this, &sPlayerBoomerangNrvStopAbovePlayer) && !al::isNerve(this, &sPlayerBoomerangNrvReturnAbovePlayer)) {
        v9 = al::isNerve(this, &sPlayerBoomerangNrvLoseSightAbovePlayer);
        if (!v9) return v9;
    }
    v9 = true;
    return v9;
}

bool PlayerBoomerang::isNearHost()
{
    sead::Vector3f diff;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f hostCenter;
    sead::Vector3f vector;
    sead::Vector3f* hostTrans = &al::getTrans(mHost);
    vector.setMul(sead::Vector3f::ey, 100.0f);
    vector2 = vector;
    vector3.setAdd(*hostTrans, vector2);
    hostCenter = vector3;
    diff.setSub(hostCenter, al::getTrans(this));
    f32 x12 = diff.x;
    f32 z = diff.z;
    return __builtin_sqrtf(x12 * x12 + 0.0f * 0.0f + z * z) < 80.0f ? 1 : 0;
}

bool PlayerBoomerang::isWallAhead()
{
    sead::Vector3f hitPos;
    sead::Vector3f arrow;
    sead::Vector3f* vector3f = &al::getVelocity(this);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    f32 z = vector3f->z;
    arrow.z = z;
    arrow.x = x5;
    arrow.y = y;
    f32 x6 = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    if (x6 > 0.0f) {
        f32 scale = 500.0f / x6;
        arrow.x = x5 * scale;
        arrow.y = y * scale;
        arrow.z = z * scale;
    }
    s32 isHit = al::getFirstPolyOnArrow(&hitPos, NULL, al::getTrans(this), arrow, NULL, NULL);
    if (isHit != 0) {
        f32 radius = al::getSensorRadius(this, "Attack");
        sead::Vector3f* vector3f2 = &al::getVelocity(this);
        f32 x17 = vector3f2->x;
        f32 z2 = vector3f2->z;
        f32 y2 = vector3f2->y;
        f32 reach = radius + __builtin_sqrtf(x17 * x17 + y2 * y2 + z2 * z2) * 2.0f;
        sead::Vector3f* vector3f3 = &al::getTrans(this);
        f32 x19 = hitPos.z - vector3f3->z;
        f32 x20 = hitPos.x - vector3f3->x;
        f32 x21 = hitPos.y - vector3f3->y;
        isHit = !(reach * reach > x20 * x20 + x21 * x21 + x19 * x19) ? 0 : 1;
    }
    return isHit;
}

void PlayerBoomerangNrvBurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    sead::Vector3f slowDownVelocity;
    sead::Vector3f vector;
    PlayerBoomerang* host = (PlayerBoomerang*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReaction(host, "\217\301\226\305[\211\212\203\161\203\142\203\147]" /* 消滅[炎ヒット] */);
        al::tryStartAction(host, "Normal");
        al::hideModel(host);
        al::invalidateHitSensors(host);
        sead::Vector3f* vector3f = &al::getVelocity(host);
        f32 x21 = vector3f->x;
        f32 y = vector3f->y;
        moveDir.z = vector3f->z;
        moveDir.x = x21;
        moveDir.y = y;
        al::normalizeOrZero(&moveDir);
        vector.setMul(moveDir, -(*host->mParam->mBurnSlowDown));
        slowDownVelocity = vector;
        al::addVelocity(host, slowDownVelocity);
    }
    al::scaleVelocity(host, *host->mParam->mBurnAirResistance);
    if (!al::isGreaterEqualStep(host, *host->mParam->mBurnStep)) return;
    al::setVelocityZero(host);
    host->kill();
}

void PlayerBoomerangNrvWait::execute(al::NerveKeeper* a1)
{

}

void PlayerBoomerangNrvSpin::execute(al::NerveKeeper* a1)
{
    PlayerBoomerang* host = (PlayerBoomerang*)a1->mHost;
    host->reflectWall();
    if (!al::isGreaterStep(host, host->mSpinStep)) return;
    if (!host->mIsReflectedBySensor) {
        al::setNerve(host, &sPlayerBoomerangNrvBrake);
        return;
    }
    al::turnToTarget(host, al::getTrans(host->mHost), 180.0f);
    al::setNerve(host, &sPlayerBoomerangNrvReturn);
}

void PlayerBoomerangNrvBreak::execute(al::NerveKeeper* a1)
{
    PlayerBoomerang* host = (PlayerBoomerang*)a1->mHost;
    if (!al::isGreaterEqualStep(host, *host->mParam->mBreakIntervalStep)) return;
    al::setVelocityZero(host);
    host->kill();
}

void PlayerBoomerangNrvReturnAbovePlayer::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeReturn();
}

void PlayerBoomerangNrvLoseSightAbovePlayer::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeLoseSight();
}

void PlayerBoomerangNrvStopAbovePlayer::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeStop();
}

void PlayerBoomerangNrvBrakeAbovePlayer::execute(al::NerveKeeper* a1)
{
    ((PlayerBoomerang*)a1->mHost)->exeBrake();
}
