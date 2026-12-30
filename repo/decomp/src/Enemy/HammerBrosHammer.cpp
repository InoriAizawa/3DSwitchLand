#include "Enemy/HammerBrosHammerParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunBoomerangParts.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HammerBros.hpp"
#include "Enemy/HammerBrosHammer.hpp"
#include "Enemy/HammerBrosHammerParam.hpp"
#include "Enemy/HammerBrosParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/HammerBrosHammerNrvHold.hpp"
#include "Library/Nerve/HammerBrosHammerNrvMove.hpp"
#include "Library/Nerve/HammerBrosNrvBlowDown.hpp"
#include "Library/Nerve/HammerBrosNrvHipDropDown.hpp"
#include "Library/Nerve/HammerBrosNrvPressDown.hpp"
#include "Library/Nerve/HammerBrosNrvPressDownBlow.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Broken hammers let out no more than three coins.
bool HammerBros::tryCountHammerCoin()
{
    s32 v;
    s32 hammerCoinNum = mHammerCoinNum;
    if (hammerCoinNum < 3) {
        mHammerCoinNum = hammerCoinNum + 1;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void HammerBrosHammer::vf70()
{

}

bool HammerBrosHammer::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f up;
    const char* reactionName;
    bool isReceived = isThrown();
    if (isReceived) {
        if (!al::isMsg9(msg)) {
            if (!al::isMsgPlayerStatueTouch(msg)) {
                isReceived = rp::isMsgBlowDown(msg);
                if (!isReceived) return isReceived;
                if (!al::isMsgPlayerFireBallAttack(msg)) {
                    rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                    s32 isCountUpCoin = 1;
                    if (al::isMsgPlayerBoomerangAttack(msg) || al::isMsgKickKouraAttack(msg)) isCountUpCoin = 0;
                    if (mCoinHost->tryCountHammerCoin()) {
                        if (isCountUpCoin == 0) {
                            sead::Vector3f* gravity = &al::getGravity(this);
                            f32 x13 = -gravity->y;
                            f32 x14 = -gravity->z;
                            up.x = -gravity->x;
                            up.y = x13;
                            up.z = x14;
                            sead::Vector3f* trans = &al::getTrans(this);
                            rp::tryAppearPopCoin((al::LiveActor*)mHolder, *trans, up);
                        } else {
                            sead::Vector3f* trans2 = &al::getTrans(this);
                            rp::appearCountUpCoinAt((al::LiveActor*)mHolder, *trans2);
                        }
                    }
                    al::setVelocityZero(this);
                    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
                    al::LiveActor::kill();
                    if (al::isMsgPlayerInvincibleAttack(msg)) {
                        isReceived = false;
                        return isReceived;
                    }
                }
                return true;
            }
            reactionName = "\224\152\211\363" /* 破壊 */;
            al::setVelocityZero(this);
        } else {
            if (mCoinHost->tryCountHammerCoin()) {
                sead::Vector3f* trans3 = &al::getTrans(this);
                rp::appearCountUpCoinAt((al::LiveActor*)mHolder, *trans3);
            }
            reactionName = "\224\152\211\363" /* 破壊 */;
            al::setVelocityZero(this);
        }
        al::startHitReaction(this, reactionName);
        al::LiveActor::kill();
        isReceived = true;
    }
    return isReceived;
}

void HammerBrosHammer::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    sead::Vector3f* trans_ = &al::getTrans(this);
    f32 diffX = trans_->x - mTargetTrans.x;
    HammerBrosHammerParam* param = mParam;
    f32 diffZ = trans_->z - mTargetTrans.z;
    f32 nearDistance = *param->mNearDistance;
    if (!(diffX * diffX + diffZ * diffZ < nearDistance * nearDistance)) {
        sead::Vector3f* trans2 = &al::getTrans(this);
        f32 diffX2 = trans2->x - mTargetTrans.x;
        HammerBrosHammerParam* param2 = mParam;
        f32 diffZ2 = trans2->z - mTargetTrans.z;
        f32 middleDistance = *param2->mMiddleDistance;
        if (!(diffX2 * diffX2 + diffZ2 * diffZ2 < middleDistance * middleDistance)) {
            startParabola(*param2->mMaxHeight, *param2->mGravity, 0.0f);
        } else {
            startParabola(*param2->mMaxHeightMiddle, *param2->mGravityMiddle, 50.0f);
        }
    } else {
        startParabola(*param->mMaxHeightMiddle, *param->mGravityNear, 0.0f);
    }
    sead::Vector3f* transPtr = al::getTransPtr(this);
    al::calcJointPos(transPtr, mHost, "HandR");
    alLiveActorFunction::calcAnimDirect(this);
    al::tryStartAction(this, "Spin");
    al::onCollide(this);
    al::setNerve(this, &sHammerBrosHammerNrvMove);
}

void HammerBrosHammer::attachToHand()
{
    al::attachToJointAndUpdate(this, mHost, "HandR");
}

void HammerBrosHammer::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other) || !al::isSensorName(self, "Attack") || !isThrown() || (al::isNerve(this, &sHammerBrosHammerNrvMove) && al::isLessStep(this, *mParam->mSensorInvalidStep)) || mHost->isDown() || !al::sendMsgEnemyAttack(other, self)) return;
    al::setVelocityZero(this);
    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
    al::LiveActor::kill();
}

void HammerBrosHammer::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "HammerBrosHammer", NULL);
    void* param = operator new(0x28);
    if (param) {
        HammerBros* host = mHost;
        void* newParam = param;
        field<s32>(newParam, 0x0) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\213\363\213\103\222\357\215\122]" /* ハンマー[空気抵抗] */);
        field<s32>(newParam, 0x4) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\217\144\227\315]" /* ハンマー[重力] */);
        field<s32>(newParam, 0x8) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\217\144\227\315(\222\206\213\227\227\243)]" /* ハンマー[重力(中距離)] */);
        field<s32>(newParam, 0xC) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\217\144\227\315(\213\337\213\227\227\243)]" /* ハンマー[重力(近距離)] */);
        field<s32>(newParam, 0x10) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\221\254\223\170(\213\337\213\227\227\243)]" /* ハンマー[速度(近距離)] */);
        field<s32>(newParam, 0x14) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\215\305\221\345\215\202\202\263]" /* ハンマー[最大高さ] */);
        field<s32>(newParam, 0x18) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\215\305\221\345\215\202\202\263(\222\206\213\227\227\243)]" /* ハンマー[最大高さ(中距離)] */);
        field<s32>(newParam, 0x1C) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\213\337\213\227\227\243]" /* ハンマー[近距離] */);
        field<s32>(newParam, 0x20) = (s32)al::getActorParamF32(host, "\203\156\203\223\203\175\201\133[\222\206\213\227\227\243]" /* ハンマー[中距離] */);
        param = newParam;
        field<s32>(newParam, 0x24) = (s32)al::getActorParamS32(host, "\203\132\203\223\203\124\201\133\226\263\214\370\216\236\212\324[\210\332\223\256\212\112\216\156\216\236]" /* センサー無効時間[移動開始時] */);
    }
    mParam = (HammerBrosHammerParam*)param;
    al::initNerve(this, &sHammerBrosHammerNrvHold, 0);
    makeActorDead();
}

void HammerBrosHammer::kill()
{
    al::validateClipping(this);
    al::setVelocityZero(this);
    al::startHitReaction(this, "\224\152\211\363" /* 破壊 */);
    al::LiveActor::kill();
}

void HammerBrosHammer::appear()
{
    al::LiveActor::appear();
    al::setVelocityZero(this);
    al::offCollide(this);
    al::setNerve(this, &sHammerBrosHammerNrvHold);
}

// Sets the speed that brings the hammer to the target, or as far as it reaches.
void HammerBrosHammer::startParabola(f32 maxHeight, f32 gravity, f32 shortDistance)
{
    s32 work[15];
    ((sead::Vector3f*)((s32)work + 0x30))->setSub(mTargetTrans, al::getTrans(this));
    s32 targetDiffX = field<s32>(work, 0x30);
    s32 targetDiffZ = field<s32>(work, 0x38);
    field<s32>(work, 0xC) = targetDiffX;
    field<s32>(work, 0x14) = targetDiffZ;
    field<f32>(work, 0x10) = 0.0f;
    field<s32>(work, 0x18) = targetDiffX;
    field<f32>(work, 0x1C) = 0.0f;
    field<s32>(work, 0x20) = targetDiffZ;
    al::normalizeOrZero((sead::Vector3f*)((s32)work + 0x18));
    f32 moveX = field<f32>(work, 0xC);
    f32 moveY = field<f32>(work, 0x10);
    f32 moveZ = field<f32>(work, 0x14);
    f32 reach = mReach;
    f32 distanceSq = moveX * moveX + moveY * moveY + moveZ * moveZ;
    if (distanceSq > reach * reach && __builtin_sqrtf(distanceSq) > 0.0f) {
        f32 limitRate = reach / __builtin_sqrtf(distanceSq);
        field<f32>(work, 0xC) = moveX * limitRate;
        field<f32>(work, 0x10) = moveY * limitRate;
        field<f32>(work, 0x14) = moveZ * limitRate;
    }
    ((sead::Vector3f*)work)->setAdd(al::getTrans(this), *(sead::Vector3f*)((s32)work + 0xC));
    copy<3>(&mLandTrans, work);
    f32 landDiffX = field<f32>(work, 0xC);
    f32 landDiffY = field<f32>(work, 0x10);
    f32 landDiffZ = field<f32>(work, 0x14);
    f32 jumpSpeed = __builtin_sqrtf(gravity * 2.0f * maxHeight);
    ((sead::Vector3f*)work)->setMul(*(sead::Vector3f*)((s32)work + 0x18), (__builtin_sqrtf(landDiffX * landDiffX + landDiffY * landDiffY + landDiffZ * landDiffZ) - shortDistance) * gravity / (jumpSpeed * 2.0f));
    copy<3>((void*)((s32)work + 0x24), work);
    field<f32>(work, 0x28) = jumpSpeed;
    al::setVelocity(this, *(sead::Vector3f*)((s32)work + 0x24));
}

bool HammerBros::isDown()
{
    bool isDownState;
    if (!al::isNerve(this, &sHammerBrosNrvBlowDown) && !al::isNerve(this, &sHammerBrosNrvPressDown) && !al::isNerve(this, &sHammerBrosNrvPressDownBlow)) {
        isDownState = al::isNerve(this, &sHammerBrosNrvHipDropDown);
        if (!isDownState) return isDownState;
    }
    isDownState = true;
    return isDownState;
}

bool HammerBrosHammer::isThrown()
{
    return al::isNerve(this, &sHammerBrosHammerNrvMove);
}

void HammerBrosHammerNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f startTrans;
    sead::Vector3f vector;
    sead::Vector3f handPos;
    HammerBrosHammer* host = (HammerBrosHammer*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::calcJointPos(&handPos, host->mHost, "HandR");
        vector.setAdd(handPos, sHammerBrosHammerHandOffset);
        startTrans = vector;
        al::setTrans(host, startTrans);
        alLiveActorFunction::calcAnimDirect(host);
        al::invalidateClipping(host);
    }
    al::addVelocityToGravity(host, *host->mParam->mGravity);
    al::scaleVelocity(host, *host->mParam->mAirResistance);
    if (al::isCollided(host)) {
        al::setVelocityZero(host);
        al::startHitReaction(host, "\224\152\211\363" /* 破壊 */);
        host->al::LiveActor::kill();
        return;
    }
    if (rp::killByDeathAreaOrFloorCode(host) || !al::isGreaterStep(host, 0x12C)) return;
    host->kill();
}

void HammerBrosHammerNrvHold::execute(al::NerveKeeper* a1)
{
    HammerBrosHammer* host = (HammerBrosHammer*)a1->mHost;
    host->attachToHand();
}
