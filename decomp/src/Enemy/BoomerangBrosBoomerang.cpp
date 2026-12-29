#include "Enemy/BoomerangBrosBoomerang.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunBoomerangParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/BoomerangBrosBoomerangNrvBrake.hpp"
#include "Library/Nerve/BoomerangBrosBoomerangNrvHold.hpp"
#include "Library/Nerve/BoomerangBrosBoomerangNrvMove.hpp"
#include "Library/Nerve/BoomerangBrosBoomerangNrvReturn.hpp"
#include "Library/Nerve/BoomerangBrosBoomerangNrvStop.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBoomerangGravity.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::LiveActor::func_00148A50()
{

}

bool BoomerangBrosBoomerang::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f firePopDir;
    sead::Vector3f popDir;
    s32 result;
    sead::Vector3f* vector3f6;
    bool isReceived = isThrown();
    if (isReceived) {
        if (!rp::isMsgPlayerTrample(msg, other, self) || !al::isSensorHeightNear(this, self, other, 15.0f)) {
            if (!rp::isMsgPlayerHipDropAll(msg)) {
                if (al::isMsgPlayerStatueTouch(msg)) {
                    al::setVelocityZero(this);
                    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
                    al::hideShadow(this);
                    kill();
                    return true;
                }
                isReceived = rp::isMsgBlowDown(msg);
                if (!isReceived) return isReceived;
                rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                if (!al::isMsgPlayerFireBallAttack(msg)) {
                    s32 isCountUp = 1;
                    if (al::isMsgPlayerBoomerangAttack(msg) || al::isMsgKickKouraAttack(msg)) isCountUp = 0;
                    if (mCoinHost->tryCountBoomerangCoin()) {
                        if (isCountUp == 0) {
                            sead::Vector3f* vector3f = &al::getGravity(this);
                            f32 x21 = -vector3f->y;
                            f32 x22 = -vector3f->z;
                            popDir.x = -vector3f->x;
                            popDir.y = x21;
                            popDir.z = x22;
                            sead::Vector3f* vector3f2 = &al::getTrans(this);
                            rp::tryAppearPopCoin((al::LiveActor*)mHolder, *vector3f2, popDir);
                        } else {
                            sead::Vector3f* vector3f3 = &al::getTrans(this);
                            rp::appearCountUpCoinAt((al::LiveActor*)mHolder, *vector3f3);
                        }
                    }
                    al::setVelocityZero(this);
                    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
                    al::hideShadow(this);
                    kill();
                } else {
                    if (mCoinHost->tryCountBoomerangCoin()) {
                        sead::Vector3f* vector3f4 = &al::getGravity(this);
                        f32 x51 = -vector3f4->y;
                        f32 x52 = -vector3f4->z;
                        firePopDir.x = -vector3f4->x;
                        firePopDir.y = x51;
                        firePopDir.z = x52;
                        sead::Vector3f* vector3f5 = &al::getTrans(this);
                        rp::tryAppearPopCoin((al::LiveActor*)mHolder, *vector3f5, firePopDir);
                    }
                    al::setVelocityZero(this);
                    al::startHitReaction(this, "\224\152\211\363[\211\212\203\161\203\142\203\147]" /* 破壊[炎ヒット] */);
                    al::hideShadow(this);
                    kill();
                }
                if (al::isMsgPlayerInvincibleAttack(msg)) {
                    result = 0;
                } else {
                    result = 1;
                }
                return result;
            }
            if (!mCoinHost->tryCountBoomerangCoin()) goto L30;
        } else if (!mCoinHost->tryCountBoomerangCoin()) {
            goto L30;
        }
        vector3f6 = &al::getTrans(this);
        rp::appearCountUpCoinAt((al::LiveActor*)mHolder, *vector3f6);
    L30:;
        al::setVelocityZero(this);
        al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
        al::hideShadow(this);
        kill();
        isReceived = true;
    }
    return isReceived;
}

void BoomerangBrosBoomerang::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    al::setTrans(this, trans);
    al::setVelocity(this, velocity);
    mMoveDir = velocity;
    if (al::isNearZero(mMoveDir, 0.001f)) al::calcFrontDir(&mMoveDir, mHost);
    al::normalize(&mMoveDir);
    f32 x17 = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    f32 speed = __builtin_sqrtf(x17 * x17 + y * y + z * z);
    mSpeed = speed;
    mMoveTime = toInt(mReach / speed);
    al::onCollide(this);
    al::tryStartAction(this, "Spin");
    al::setNerve(this, &sBoomerangBrosBoomerangNrvMove);
}

void BoomerangBrosBoomerang::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other) || !al::isSensorName(self, "Attack") || (!al::isNerve(this, &sBoomerangBrosBoomerangNrvMove) && !al::isNerve(this, &sBoomerangBrosBoomerangNrvBrake) && !al::isNerve(this, &sBoomerangBrosBoomerangNrvStop) && !al::isNerve(this, &sBoomerangBrosBoomerangNrvReturn)) || !al::isSensorHeightNear(this, other, self, 15.0f) || !al::sendMsgEnemyAttack(other, self)) return;
    al::setVelocityZero(this);
    al::startHitReaction(this, "\224\152\211\363[\203\166\203\214\203\103\203\204\201\133\203\161\203\142\203\147]" /* 破壊[プレイヤーヒット] */);
    al::hideShadow(this);
    kill();
}

void BoomerangBrosBoomerang::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BoomerangBrosBoomerang", NULL);
    void* param = operator new(8);
    if (param) {
        BoomerangBros* host = mHost;
        void* p2 = param;
        field<s32>(p2, 0x0) = (s32)al::getActorParamF32(host, "\203\165\201\133\203\201\203\211\203\223[\203\165\203\214\201\133\203\114\213\255\202\263]" /* ブーメラン[ブレーキ強さ] */);
        param = p2;
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(host, "\203\165\201\133\203\201\203\211\203\223[\222\133\223\137\222\342\216\176\216\236\212\324]" /* ブーメラン[端点停止時間] */);
    }
    mParam = (BoomerangBrosBoomerangParam*)param;
    mColliderRadius = al::getColliderRadius(this);
    al::initNerve(this, &sBoomerangBrosBoomerangNrvHold, 0);
    makeActorDead();
}

void BoomerangBrosBoomerang::appear()
{
    al::LiveActor::appear();
    al::attachToJointAndUpdate(this, mHost, "HandR");
    al::setColliderRadius(this, mColliderRadius);
    al::setVelocityZero(this);
    al::offCollide(this);
    al::showShadow(this);
    al::setNerve(this, &sBoomerangBrosBoomerangNrvHold);
}

void BoomerangBrosBoomerang::startHold()
{
    al::offCollide(this);
    al::setNerve(this, &sBoomerangBrosBoomerangNrvHold);
}

BoomerangBrosBoomerang::BoomerangBrosBoomerang(BoomerangBros* host, const char* name, f32 reach)
    : al::LiveActor(name)
{
    mParam = NULL;
    mHost = host;
    mHolder = NULL;
    mCoinHost = host;
    mMoveDir = *&sead::Vector3f::ez;
    mSpeed = 0.0f;
    mMoveTime = 0;
    mColliderRadius = 0.0f;
    mReach = reach;
    s32 x5 = bits(sead::Vector3f::ez.x);
    s32 y = bits(sead::Vector3f::ez.y);
    unk98 = bits(sead::Vector3f::ez.z);
    unk90 = x5;
    unk94 = y;
}

bool BoomerangBros::tryCountBoomerangCoin()
{
    s32 v;
    s32 boomerangCoinNum = mBoomerangCoinNum;
    if (boomerangCoinNum < 3) {
        mBoomerangCoinNum = boomerangCoinNum + 1;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool BoomerangBrosBoomerang::isThrown()
{
    bool v4;
    if (!al::isNerve(this, &sBoomerangBrosBoomerangNrvMove) && !al::isNerve(this, &sBoomerangBrosBoomerangNrvBrake) && !al::isNerve(this, &sBoomerangBrosBoomerangNrvStop)) {
        v4 = al::isNerve(this, &sBoomerangBrosBoomerangNrvReturn);
        if (!v4) return v4;
    }
    v4 = true;
    return v4;
}

void BoomerangBrosBoomerangNrvHold::execute(al::NerveKeeper* a1)
{
    BoomerangBrosBoomerang* host = (BoomerangBrosBoomerang*)a1->mHost;
    al::attachToJointAndUpdate(host, host->mHost, "HandR");
}

void BoomerangBrosBoomerangNrvMove::execute(al::NerveKeeper* a1)
{
    BoomerangBrosBoomerang* host = (BoomerangBrosBoomerang*)a1->mHost;
    if (al::isCollidedWall(host)) {
        al::setVelocityZero(host);
        al::startHitReaction(host, "\224\152\211\363" /* 破壊 */);
        al::hideShadow(host);
        host->kill();
    }
    if (!al::isGreaterStep(host, host->mMoveTime)) return;
    al::setNerve(host, &sBoomerangBrosBoomerangNrvBrake);
}

void BoomerangBrosBoomerangNrvReturn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f accel;
    sead::Vector3f backDir;
    sead::Vector3f vector;
    BoomerangBrosBoomerang* host = (BoomerangBrosBoomerang*)a1->mHost;
    f32 brake = *host->mParam->mBrake;
    f32 x = -host->mMoveDir.z;
    f32 x2 = -host->mMoveDir.y;
    backDir.x = -host->mMoveDir.x;
    backDir.y = x2;
    backDir.z = x;
    vector.setMul(backDir, brake);
    accel = vector;
    al::addVelocityLimit(host, accel, host->mSpeed);
    if (al::isCollidedWall(host)) {
        al::setVelocityZero(host);
        al::startHitReaction(host, "\224\152\211\363" /* 破壊 */);
        al::hideShadow(host);
        host->kill();
    }
    if (al::isGreaterStep(host, 0xD2)) {
        al::setVelocityZero(host);
        al::startHitReaction(host, "\203\136\203\103\203\175\201\133\217\301\226\305" /* タイマー消滅 */);
        host->kill();
    }
}

void BoomerangBrosBoomerangNrvStop::execute(al::NerveKeeper* a1)
{
    BoomerangBrosBoomerang* host = (BoomerangBrosBoomerang*)a1->mHost;
    if (!al::isGreaterStep(host, *host->mParam->mStopTime)) return;
    al::setNerve(host, &sBoomerangBrosBoomerangNrvReturn);
}

void BoomerangBrosBoomerangNrvBrake::execute(al::NerveKeeper* a1)
{
    sead::Vector3f accel;
    sead::Vector3f backDir;
    sead::Vector3f vector;
    BoomerangBrosBoomerang* host = (BoomerangBrosBoomerang*)a1->mHost;
    f32 brake = *host->mParam->mBrake;
    f32 x = host->mMoveDir.x;
    f32 y = host->mMoveDir.y;
    backDir.z = -host->mMoveDir.z;
    backDir.x = -x;
    backDir.y = -y;
    vector.setMul(backDir, brake);
    accel = vector;
    al::addVelocity(host, accel);
    if (al::isNearZero(al::getVelocity(host), 0.001f) || al::isReverseDirection(al::getVelocity(host), host->mMoveDir, 0.01f)) {
        al::setVelocityZero(host);
        al::setNerve(host, &sBoomerangBrosBoomerangNrvStop);
    }
}
