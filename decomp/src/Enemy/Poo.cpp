#include "Enemy/Poo.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/ThrowObjQueue.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/PooNrvAppear.hpp"
#include "Library/Nerve/PooNrvAppearFirst.hpp"
#include "Library/Nerve/PooNrvBlowDown.hpp"
#include "Library/Nerve/PooNrvDisappear.hpp"
#include "Library/Nerve/PooNrvHide.hpp"
#include "Library/Nerve/PooNrvPressDown.hpp"
#include "Library/Nerve/PooNrvThrow.hpp"
#include "Library/Nerve/PooNrvThrowWait.hpp"
#include "Library/Nerve/PooNrvWaitFirst.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void rp::startBlowDown(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* stateBlowDown)
{
    al::onCollide(stateBlowDown->mActor);
    rp::startHitReactionBlowHitByMsg(msg, stateBlowDown->mActor, other, self);
    stateBlowDown->setBlowDirFromSensor(other);
    stateBlowDown->mMsg = msg;
}

bool Poo::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isSensorName(self, "Body")) {
        if (al::isMsg53(msg)) {
            rp::startBlowDown(msg, other, self, mStateBlowDown);
            al::setNerve(this, &sPooNrvBlowDown);
            al::onCollide(this);
            al::invalidateHitSensors(this);
            return true;
        }
        if (!rp::isMsgTrample7Or10(msg)) {
            if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, &sPooNrvPressDown)) {
                if (al::isMsgPlayerBoomerangAttack(msg)) {
                    f32 y = other->mPosition.y;
                    sead::Vector3f* vector3f = &al::getTrans(this);
                    if (vector3f->y + 3.0f > y) return false;
                }
                if (!rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sPooNrvBlowDown)) return false;
                al::onCollide(this);
            }
            al::invalidateHitSensors(this);
        } else {
            al::setNerve(this, &sPooNrvPressDown);
            al::invalidateHitSensors(this);
            rp::startHitReactionAttackerByMsg(msg, self, other);
        }
        return true;
    }
    return false;
}

void Poo::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorName(self, "Attack")) {
        al::sendMsg41(other, self);
        if (al::isSensorPlayer(other)) rp::sendMsgEnemyAttackUnlessTrampled(other, self);
    }
}

void Poo::init(const al::ActorInitInfo& info)
{
    s32 faceArg;
    s32 b30;
    s32 throwObjKind;
    CoinPopUp* coin;
    sead::Vector3f* throwVelocity;
    BombHei* bomb;
    al::LiveActor* hole;
    PooSpanner* spanner;
    al::initActor(this, info);
    al::initNerve(this, &sPooNrvWaitFirst, 1);
    rp::initItemCoin(this, info, 1);
    bool isExistHole = al::isObjectName(info, "Poo");
    if (isExistHole) {
        hole = new al::LiveActor("\203\175\203\223\203\172\201\133\203\213\223\171\221\344" /* マンホール土台 */);
        al::initChildActorWithArchiveNameNoPlacementInfo(hole, info, "PooHole", NULL);
        al::copyPose(hole, this);
        vcall<void>(hole, 0x10);
        mHole = hole;
    }
    s32 v17 = -1;
    throwObjKind = v17;
    al::tryGetArg0(&throwObjKind, info);
    faceArg = v17;
    s32 isExistFaceArg = al::tryGetArg1(&faceArg, info);
    if (isExistFaceArg != 0) mIsFaceToPlayerFirst = true;
    if (isExistFaceArg == 0) mIsFaceToPlayerFirst = false;
    al::tryGetArg2(&mHideTime, info);
    b30 = v17;
    al::tryGetArg3(&b30, info);
    s32 throwObjKind2 = throwObjKind;
    if (throwObjKind2 == 1 || throwObjKind2 == 2) {
        void* coinBuffer = allocFromHeap(4, NULL, 4);
        if (coinBuffer) {
            mThrowObjs.mNum = 0;
            mThrowObjs.mObjs = (S_00125238_0*)coinBuffer;
            mThrowObjs.mCapacity = 1;
            mThrowObjs.mFirst = 0;
        }
        coin = new CoinPopUp("\203\122\203\103\203\223(\225\372\225\250\220\374)" /* コイン(放物線) */);
        al::initCreateActorNoPlacementInfo((al::LiveActor*)coin, info);
        s32 num = mThrowObjs.mNum;
        s32 capacity = mThrowObjs.mCapacity;
        s32 coinThrowObj = (s32)(coin ? (u8*)coin + 0x60 : NULL);
        if (num < capacity) {
            mThrowObjs.mNum = num + 1;
            s32 v31 = num + mThrowObjs.mFirst;
            if (v31 >= capacity) v31 -= capacity;
            mThrowObjs.mObjs[v31].unk0 = (IThrowObj*)coinThrowObj;
        }
        throwVelocity = &sPooCoinThrowVelocity;
    } else {
        if (throwObjKind2 != 3) v17 = 1;
        if (throwObjKind2 != 3) {
            void* spannerBuffer = allocFromHeap(4, NULL, 4);
            if (spannerBuffer) {
                mThrowObjs.mNum = 0;
                mThrowObjs.mObjs = (S_00125238_0*)spannerBuffer;
                mThrowObjs.mCapacity = v17;
                mThrowObjs.mFirst = 0;
            }
            spanner = new PooSpanner("\203\130\203\160\203\151(\222\274\220\374)" /* スパナ(直線) */);
            al::initCreateActorNoPlacementInfo((al::LiveActor*)spanner, info);
            s32 num3 = mThrowObjs.mNum;
            s32 capacity3 = mThrowObjs.mCapacity;
            s32 spannerThrowObj = (s32)(spanner ? (u8*)spanner + 0x60 : NULL);
            if (num3 < capacity3) {
                mThrowObjs.mNum = num3 + 1;
                s32 v46 = num3 + mThrowObjs.mFirst;
                if (v46 >= capacity3) v46 -= capacity3;
                mThrowObjs.mObjs[v46].unk0 = (IThrowObj*)spannerThrowObj;
            }
            mThrowVelocity = &sPooSpannerThrowVelocity;
            goto L71;
        }
        void* bombBuffer = allocFromHeap(8, NULL, 4);
        if (bombBuffer) {
            mThrowObjs.mNum = 0;
            mThrowObjs.mObjs = (S_00125238_0*)bombBuffer;
            mThrowObjs.mCapacity = 2;
            mThrowObjs.mFirst = 0;
        }
        for (s32 i = 0; i < 2; i++) {
            bomb = new BombHei("\203\173\203\200\202\326\202\242" /* ボムへい */);
            al::initCreateActorNoPlacementInfo((al::LiveActor*)bomb, info);
            s32 v36 = b30;
            if (v36 != -1) field<s32>(bomb, 0x78) = v36;
            vcall<void>(bomb, 0x18);
            s32 num2 = mThrowObjs.mNum;
            s32 capacity2 = mThrowObjs.mCapacity;
            s32 bombThrowObj = (s32)(bomb ? (u8*)bomb + 0x60 : NULL);
            if (num2 < capacity2) {
                mThrowObjs.mNum = num2 + 1;
                S_00125238_0* objs = mThrowObjs.mObjs;
                s32 v40 = num2 + mThrowObjs.mFirst;
                if (v40 >= capacity2) v40 -= capacity2;
                objs[v40].unk0 = (IThrowObj*)bombThrowObj;
            }
        }
        throwVelocity = &sPooBombHeiThrowVelocity;
    }
    mThrowVelocity = throwVelocity;
L71:;
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sPooNrvBlowDown, "BlowDown");
    al::offCollide(this);
    al::invalidateHitSensors(this);
    al::tryStartAction(this, "Wait");
    makeActorAppeared();
}

void Poo::kill()
{
    al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    al::startHitReactionDeath(this);
    al::LiveActor::kill();
}

void Poo::throwObj()
{
    sead::Vector3f velocity;
    sead::Vector3f offset;
    sead::Vector3f throwPos;
    sead::Vector3f localVelocity;
    sead::Vector3f localOffset;
    sead::Quatf quat;
    sead::Vector3f vector;
    localVelocity = *mThrowVelocity;
    localOffset = *&sPooThrowOffset;
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x5 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    f32 w = quatf->w;
    quat.w = w;
    quat.x = x5;
    quat.y = y;
    quat.z = z;
    f32 z2 = localOffset.z;
    f32 x6 = localOffset.x;
    f32 y2 = localOffset.y;
    f32 x7 = y * z2 - z * y2 + w * x6;
    f32 x8 = z * x6 - x5 * z2 + w * y2;
    f32 x9 = x5 * y2 - y * x6 + w * z2;
    f32 x10 = -(x5 * x6) - y * y2 - z * z2;
    offset.x = x7 * w - x8 * z + x9 * y - x10 * x5;
    offset.y = x8 * w + x7 * z - x9 * x5 - x10 * y;
    offset.z = x8 * x5 - x7 * y + x9 * w - x10 * z;
    f32 x11 = localVelocity.x;
    f32 z3 = localVelocity.z;
    f32 y3 = localVelocity.y;
    f32 x12 = z * x11 - x5 * z3 + w * y3;
    f32 x13 = y * z3 - z * y3 + w * x11;
    f32 x14 = x5 * y3 - y * x11 + w * z3;
    f32 x15 = -(x5 * x11) - y * y3 - z * z3;
    velocity.x = x13 * w - x12 * z + x14 * y - x15 * x5;
    velocity.y = x12 * w + x13 * z - x14 * x5 - x15 * y;
    velocity.z = x12 * x5 - x13 * y + x14 * w - x15 * z;
    throwPos.setAdd(al::getTrans(this), offset);
    vector = throwPos;
    mThrowObjs.throwNext(vector, quat, velocity);
}

Poo::Poo(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mHole = NULL;
    mThrowObjs.mObjs = NULL;
    mThrowObjs.mCapacity = 0;
    mThrowObjs.mFirst = 0;
    mThrowObjs.mNum = 0;
    mThrowVelocity = NULL;
    mIsFaceToPlayerFirst = false;
    mHideTime = 0x5A;
    mStateBlowDown = NULL;
}

void PooNrvHide::execute(al::NerveKeeper* a1)
{
    sead::Vector3f diff;
    Poo* host = (Poo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateHitSensors(host);
        al::tryStartAction(host, "Wait");
    }
    s32 hideTime = host->mHideTime;
    sead::Vector3f* vector3f = &al::getTrans(host);
    diff.setSub(*vector3f, rp::getPlayerPos());
    f32 x13 = diff.x;
    f32 y = diff.y;
    f32 z = diff.z;
    if (x13 * x13 + y * y + z * z <= 10000.0f || !al::isGreaterEqualStep(host, hideTime) || (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*host)) && !al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) || rp::isPlayerInvincible()) return;
    al::setNerve(host, &sPooNrvAppear);
}

void PooNrvThrow::execute(al::NerveKeeper* a1)
{
    Poo* host = (Poo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Throw");
    if (al::isStep(host, 0x14)) host->throwObj();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPooNrvThrowWait);
}

void PooNrvAppear::execute(al::NerveKeeper* a1)
{
    Poo* host = (Poo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::faceToTarget(host, rp::getPlayerPos());
        al::validateHitSensors(host);
        al::tryStartAction(host, "Appear");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPooNrvThrow);
}

void PooNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Poo* host = (Poo*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void PooNrvDisappear::execute(al::NerveKeeper* a1)
{
    Poo* host = (Poo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Disappear");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPooNrvHide);
}

void PooNrvWaitFirst::execute(al::NerveKeeper* a1)
{
    sead::Vector3f diff;
    Poo* host = (Poo*)a1->mHost;
    sead::Vector3f* vector3f = &al::getTrans(host);
    diff.setSub(*vector3f, rp::getPlayerPos());
    f32 x5 = diff.x;
    f32 y = diff.y;
    f32 z = diff.z;
    if (x5 * x5 + y * y + z * z <= 10000.0f || !al::isGreaterEqualStep(host, 0x1E) || (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*host)) && !al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) || rp::isPlayerInvincible()) return;
    al::setNerve(host, &sPooNrvAppearFirst);
}

void PooNrvPressDown::execute(al::NerveKeeper* a1)
{
    Poo* host = (Poo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void PooNrvThrowWait::execute(al::NerveKeeper* a1)
{
    Poo* host = (Poo*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ThrowWait");
    if (!al::isGreaterEqualStep(host, 0x3C)) return;
    al::setNerve(host, &sPooNrvDisappear);
}

void PooNrvAppearFirst::execute(al::NerveKeeper* a1)
{
    Poo* host = (Poo*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (host->mIsFaceToPlayerFirst) al::faceToTarget(host, rp::getPlayerPos());
        al::validateHitSensors(host);
        al::tryStartAction(host, "Appear");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPooNrvThrow);
}
