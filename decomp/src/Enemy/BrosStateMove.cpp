#include "Enemy/BrosStateMoveParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BrosMovePoint.hpp"
#include "Enemy/BrosStateMove.hpp"
#include "Enemy/BrosStateMoveParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorStateParabolicMove.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BrosStateMoveNrvEnd.hpp"
#include "Library/Nerve/BrosStateMoveNrvJump.hpp"
#include "Library/Nerve/BrosStateMoveNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void BrosStateMove::initPoints(const al::ActorInitInfo& info)
{
    s32 z;
    s32 pointNum = al::calcLinkChildNum(info);
    if (pointNum > 0) {
        mPoints.setBuffer(pointNum, operator new[](pointNum << 2));
        s32 i = 0;
        do {
            void* point = operator new(0x1C);
            al::getLinksTransAndQuat((sead::Vector3f*)point, (sead::Quatf*)((u8*)point + 0xC), info, i);
            s32 ptrNum = mPoints.mPtrNum;
            if (ptrNum < mPoints.mPtrNumMax) {
                mPoints.mPtrs[ptrNum] = point;
                mPoints.mPtrNum++;
            }
            i++;
        } while (i < pointNum);
    } else {
        mIsNoLinkedPoint = true;
        mPoints.setBuffer(1, operator new[](4));
        void* ownPoint = operator new(0x1C);
        sead::Vector3f* vector3f = &al::getTrans(mActor);
        s32 x21 = bits(vector3f->x);
        s32 y = bits(vector3f->y);
        field<s32>(ownPoint, 0x8) = bits(vector3f->z);
        field<s32>(ownPoint, 0x0) = x21;
        field<s32>(ownPoint, 0x4) = y;
        sead::Quatf* quatf = &al::getQuat(mActor);
        s32 x26 = bits(quatf->x);
        s32 y2 = bits(quatf->y);
        z = bits(quatf->z);
        field<s32>(ownPoint, 0x18) = bits(quatf->w);
        field<s32>(ownPoint, 0xC) = x26;
        field<s32>(ownPoint, 0x10) = y2;
        field<s32>(ownPoint, 0x14) = z;
        s32 ptrNum2 = mPoints.mPtrNum;
        if (ptrNum2 < mPoints.mPtrNumMax) {
            mPoints.mPtrs[ptrNum2] = ownPoint;
            mPoints.mPtrNum++;
        }
    }
    mCurrentPoint = (BrosMovePoint**)mPoints.mPtrs;
}

void BrosStateMove::selectFarthestPoint()
{
    void** ptrs = mPoints.mPtrs;
    if ((s32)mCurrentPoint == (s32)&ptrs[mPoints.mPtrNum]) mCurrentPoint = (BrosMovePoint**)ptrs;
    BrosMovePoint* currentPoint = *mCurrentPoint;
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    f32 x = currentPoint->mTrans.x - playerPos->x;
    f32 x2 = currentPoint->mTrans.y - playerPos->y;
    f32 x3 = currentPoint->mTrans.z - playerPos->z;
    void** it = mPoints.mPtrs;
    f32 maxDistanceSq = x * x + x2 * x2 + x3 * x3;
    while (it != &mPoints.mPtrs[mPoints.mPtrNum]) {
        void* ptrs22 = *it;
        sead::Vector3f* playerPos2 = &rp::getPlayerTrans();
        f32 x5 = field<f32>(ptrs22, 0x0) - playerPos2->x;
        f32 x6 = field<f32>(ptrs22, 0x4) - playerPos2->y;
        f32 x7 = field<f32>(ptrs22, 0x8) - playerPos2->z;
        f32 distanceSq = x5 * x5 + x6 * x6 + x7 * x7;
        if (maxDistanceSq < distanceSq && rp::isInUpperScreen(*(sead::Vector3f*)*it)) {
            maxDistanceSq = distanceSq;
            mCurrentPoint = (BrosMovePoint**)it;
        }
        it = &it[1];
    }
}

void BrosStateMove::kill()
{
    al::offCollide(mActor);
    mCurrentPoint = &mCurrentPoint[1];
    mIsDead = true;
}

void BrosStateMove::appear()
{
    mIsDead = false;
    void** ptrs = mPoints.mPtrs;
    if ((s32)mCurrentPoint == (s32)&ptrs[mPoints.mPtrNum]) mCurrentPoint = (BrosMovePoint**)ptrs;
    al::setNerve((al::LiveActor*)this, &sBrosStateMoveNrvStart);
}

void BrosStateMoveNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f targetTrans;
    f32 y;
    BrosStateMove* host = (BrosStateMove*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mActor, "Jump");
        al::tryStartAction(host->mWeapon, "Jump");
        if (host->mIsConnected) {
            sead::Vector3f* vector3f = al::getTransPtr(host->mActor);
            sead::Vector3f* connectedTrans = host->mConnectedTrans;
            f32 x13 = connectedTrans->x;
            y = connectedTrans->y;
            vector3f->z = connectedTrans->z;
            vector3f->x = x13;
            vector3f->y = y;
        }
        targetTrans = (*host->mCurrentPoint)->mTrans;
        BrosStateMoveParam* param = host->mParam;
        host->mParabola->start(targetTrans, *param->mMaxHeight, *param->mSpeed);
        if (host->mIsConnected) al::setVelocityZero(host->mActor);
    }
    if (host->mWeapon->mFlags.mIsClipped) {
        al::LiveActor* weapon = host->mWeapon;
        vcall<void>(weapon, 0x78);
    }
    if (al::isGreaterStep((al::IUseNerve*)host, 7) && !host->mIsConnected && host->mActor->mFlags.mIsCollideOff) al::onCollide(host->mActor);
    if (!host->mParabola->isEnd()) {
        host->mParabola->updateNerve();
        if (host->mIsConnected) {
            sead::Vector3f* connectedTrans2 = host->mConnectedTrans;
            sead::Vector3f* vector3f2 = &al::getTrans(host->mActor);
            f32 x42 = vector3f2->x;
            f32 y2 = vector3f2->y;
            connectedTrans2->z = vector3f2->z;
            connectedTrans2->x = x42;
            connectedTrans2->y = y2;
        }
    } else if (!host->mIsConnected) {
        al::addVelocityToGravity(host->mActor, 1.0f);
    }
    sead::Vector3f* vector3f3 = &rp::getPlayerTrans();
    al::turnToTarget(host->mActor, *vector3f3, *host->mParam->mTurnSpeed);
    if (host->mIsAdjustShadowLength) {
        rp::updateShadowLengthToGround(host->mActor, 100.0f);
        rp::updateShadowLengthToGround(host->mWeapon, 30.0f);
    }
    if (!al::isGreaterStep((al::IUseNerve*)host, 7) || ((!host->mIsConnected || !host->mParabola->isEnd()) && !al::isOnGround_002684F8(host->mActor, 0))) return;
    al::setVelocityZero(host->mActor);
    al::tryStartAction(host->mActor, "JumpEnd");
    al::tryStartAction(host->mWeapon, "JumpEnd");
    al::setNerve((al::LiveActor*)host, &sBrosStateMoveNrvEnd);
}

BrosStateMove::BrosStateMove(al::LiveActor* actor, const al::ActorInitInfo& info, al::LiveActor* weapon, sead::Vector3f* connectedTrans, bool isAdjustShadowLength, bool isConnected)
{
    mActor = actor;
    mPoints.mPtrNum = 0;
    mPoints.mPtrNumMax = 0;
    mPoints.mPtrs = NULL;
    mCurrentPoint = NULL;
    mParabola = new al::ActorStateParabolicMove(actor, !connectedTrans ? 1 : 0);
    mIsNoLinkedPoint = false;
    mConnectedTrans = connectedTrans;
    mWeapon = weapon;
    mIsAdjustShadowLength = isAdjustShadowLength;
    mIsConnected = isConnected;
    initNerve(&sBrosStateMoveNrvStart, 0);
    void* param = operator new(0xC);
    if (param) {
        al::LiveActor* actor2 = mActor;
        void* p4 = param;
        field<s32>(p4, 0x0) = (s32)al::getActorParamF32(actor2, "\225\372\225\250\220\374\210\332\223\256[\215\305\221\345\215\202\202\263]" /* 放物線移動[最大高さ] */);
        field<s32>(p4, 0x4) = (s32)al::getActorParamF32(actor2, "\225\372\225\250\220\374\210\332\223\256[\221\254\223\170]" /* 放物線移動[速度] */);
        param = p4;
        field<s32>(p4, 0x8) = (s32)al::getActorParamF32(actor2, "\203\127\203\203\203\223\203\166\221\117[\223\135\211\361\221\254\223\170]" /* ジャンプ前[転回速度] */);
    }
    mParam = (BrosStateMoveParam*)param;
    initPoints(info);
}

void rp::updateShadowLengthToGround(al::LiveActor* actor, f32 offset)
{
    sead::Vector3f hitPos;
    sead::Vector3f arrow;
    f32 length;
    sead::Vector3f* trans = &al::getTrans(actor);
    sead::Vector3f* vector3f2 = &al::getGravity(actor);
    f32 x5 = vector3f2->x;
    f32 y = vector3f2->y;
    arrow.z = vector3f2->z;
    arrow.x = x5;
    arrow.y = y;
    arrow.setMul(arrow, 600.0f);
    if (!al::getFirstPolyOnArrow(&hitPos, NULL, *trans, arrow, NULL, NULL)) {
        length = -1.0f;
    } else {
        f32 x14 = trans->x - hitPos.x;
        f32 x15 = trans->y - hitPos.y;
        f32 x16 = trans->z - hitPos.z;
        length = __builtin_sqrtf(x14 * x14 + x15 * x15 + x16 * x16);
    }
    if (length <= 0.0f) return;
    al::setShadowLengthAll(actor, length + offset);
    al::getShadowSize(actor, 0);
}

void BrosStateMoveNrvEnd::execute(al::NerveKeeper* a1)
{
    BrosStateMove* host = (BrosStateMove*)a1->mHost;
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}

void BrosStateMoveNrvStart::execute(al::NerveKeeper* a1)
{
    BrosStateMove* host = (BrosStateMove*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mActor, "JumpStart");
        al::LiveActor* weapon = host->mWeapon;
        weapon->appear();
        al::tryStartAction(host->mWeapon, "JumpStart");
    }
    if (!al::isActionEnd(host->mActor)) return;
    al::setNerve((al::LiveActor*)host, &sBrosStateMoveNrvJump);
}
