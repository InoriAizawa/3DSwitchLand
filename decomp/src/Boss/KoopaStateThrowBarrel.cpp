#include "Boss/KoopaStateThrowBarrel.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/ThrowObjQueue.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateThrowBarrelNrvSideStep.hpp"
#include "Library/Nerve/KoopaStateThrowBarrelNrvThrow.hpp"
#include "Library/Nerve/KoopaStateThrowBarrelNrvThrowStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/Barrel.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool Koopa::isPlayerInCurrentMovePoint()
{
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    return movePointKeeper->getCurrentPoint()->isInRange(*vector3f);
}

void KoopaStateThrowBarrel::appear()
{
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f minusSidePos;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f endTrans;
    sead::Vector3f sideDir;
    sead::Vector3f diff;
    sead::Vector3f vector;
    f32 y;
    const char* actionName;
    Koopa* koopa;
    sead::Vector3f* moveEndTrans = &mKoopa->getMoveEndTrans();
    f32 x = moveEndTrans->x;
    f32 z = moveEndTrans->z;
    endTrans.y = moveEndTrans->y;
    endTrans.x = x;
    endTrans.z = z;
    sead::Vector3f* vector3f = &al::getTrans(mKoopa);
    y = vector3f->y;
    f32 x2 = vector3f->x;
    mStartTrans.z = vector3f->z;
    mStartTrans.y = y;
    mStartTrans.x = x2;
    sead::Quatf* quatf = &al::getQuat(mKoopa);
    f32 x7 = quatf->x;
    f32 y2 = quatf->y;
    f32 z2 = quatf->z;
    mStartQuat.w = quatf->w;
    mStartQuat.x = x7;
    mStartQuat.y = y2;
    mStartQuat.z = z2;
    sead::Quatf* moveEndQuat = &mKoopa->getMoveEndQuat();
    f32 x8 = moveEndQuat->x;
    f32 y3 = moveEndQuat->y;
    f32 z3 = moveEndQuat->z;
    mEndQuat.w = moveEndQuat->w;
    mEndQuat.x = x8;
    mEndQuat.y = y3;
    mEndQuat.z = z3;
    al::calcSideDirByQuat(&sideDir, mEndQuat);
    vector.setMul(sideDir, -200.0f);
    vector3 = vector;
    vector4.setAdd(endTrans, vector3);
    minusSidePos = vector4;
    vector6.setSub(mStartTrans, minusSidePos);
    diff = vector6;
    if (!al::isNearZero(diff, 0.001f)) {
        vector7.setMul(sideDir, -200.0f);
        vector2 = vector7;
        vector8.setAdd(endTrans, vector2);
        mEndTrans = vector8;
        actionName = "TurnR";
        koopa = mKoopa;
    } else {
        vector9.setMul(sideDir, 200.0f);
        vector5 = vector9;
        vector10.setAdd(endTrans, vector5);
        mEndTrans = vector10;
        actionName = "TurnL";
        koopa = mKoopa;
    }
    al::tryStartAction(koopa, actionName);
    al::setNerve((al::LiveActor*)this, &sKoopaStateThrowBarrelNrvSideStep);
    mIsDead = false;
}

KoopaStateThrowBarrel::KoopaStateThrowBarrel(Koopa* koopa, const al::ActorInitInfo& info)
{
    f32 z;
    Barrel* barrel3_;
    Barrel* barrel1;
    Barrel* barrel2_;
    mKoopa = koopa;
    mStartTrans = *&sead::Vector3f::zero;
    mEndTrans = *&sead::Vector3f::zero;
    mStartQuat = *&sead::Quatf::unit;
    f32 x = sead::Quatf::unit.x;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x2 = data_00430508;
    mEndQuat.w = flt((s32)data_0043050C);
    mEndQuat.z = x2;
    mEndQuat.x = x;
    mEndQuat.y = s_00430504;
    z = sead::Vector3f::zero.z;
    copy<2>(&mBarrelOffset, (void*)&sead::Vector3f::zero);
    mBarrelOffset.z = z;
    mBarrels.mObjs = NULL;
    mBarrels.mCapacity = 0;
    mBarrels.mFirst = 0;
    mBarrels.mNum = 0;
    void* barrelBuffer = allocFromHeap(0xC, NULL, 4);
    if (barrelBuffer) {
        mBarrels.mNum = 0;
        mBarrels.mObjs = (S_00125238_0*)barrelBuffer;
        mBarrels.mCapacity = 3;
        mBarrels.mFirst = 0;
    }
    barrel1 = new Barrel("\222\115" /* 樽 */);
    al::initCreateActorNoPlacementInfo((al::LiveActor*)barrel1, info);
    s32 num = mBarrels.mNum;
    s32 capacity = mBarrels.mCapacity;
    s32 throwObj1 = (s32)(barrel1 ? (u8*)barrel1 + 0x60 : NULL);
    if (num < capacity) {
        mBarrels.mNum = num + 1;
        s32 capacity2 = mBarrels.mCapacity;
        s32 slot1 = num + mBarrels.mFirst;
        if (slot1 >= capacity2) slot1 -= capacity2;
        mBarrels.mObjs[slot1].unk0 = (IThrowObj*)throwObj1;
    }
    barrel2_ = new Barrel("\222\115" /* 樽 */);
    al::initCreateActorNoPlacementInfo((al::LiveActor*)barrel2_, info);
    s32 num2 = mBarrels.mNum;
    s32 capacity3 = mBarrels.mCapacity;
    s32 throwObj2 = (s32)(barrel2_ ? (u8*)barrel2_ + 0x60 : NULL);
    if (num2 < capacity3) {
        mBarrels.mNum = num2 + 1;
        s32 capacity4 = mBarrels.mCapacity;
        s32 slot2 = num2 + mBarrels.mFirst;
        if (slot2 >= capacity4) slot2 -= capacity4;
        mBarrels.mObjs[slot2].unk0 = (IThrowObj*)throwObj2;
    }
    barrel3_ = new Barrel("\222\115" /* 樽 */);
    al::initCreateActorNoPlacementInfo((al::LiveActor*)barrel3_, info);
    s32 num3 = mBarrels.mNum;
    s32 capacity5 = mBarrels.mCapacity;
    s32 throwObj3 = (s32)(barrel3_ ? (u8*)barrel3_ + 0x60 : NULL);
    if (num3 < capacity5) {
        mBarrels.mNum = num3 + 1;
        s32 capacity6 = mBarrels.mCapacity;
        s32 slot3 = num3 + mBarrels.mFirst;
        if (slot3 >= capacity6) slot3 -= capacity6;
        mBarrels.mObjs[slot3].unk0 = (IThrowObj*)throwObj3;
    }
    initNerve(&sKoopaStateThrowBarrelNrvSideStep, 0);
}

void KoopaStateThrowBarrelNrvSideStep::execute(al::NerveKeeper* a1)
{
    KoopaStateThrowBarrel* host = (KoopaStateThrowBarrel*)a1->mHost;
    f32 moveRate = al::calcNerveRate((al::IUseNerve*)host, 0x14);
    al::lerpVec(al::getTransPtr(host->mKoopa), host->mStartTrans, host->mEndTrans, moveRate);
    f32 rotateRate = al::calcNerveRate((al::IUseNerve*)host, 0x14);
    al::slerpQuat(al::getQuatPtr(host->mKoopa), host->mStartQuat, host->mEndQuat, rotateRate);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x14)) return;
    if (!host->mKoopa->isPlayerInCurrentMovePoint()) {
        host->kill();
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaStateThrowBarrelNrvThrowStart);
}

void KoopaStateThrowBarrelNrvThrow::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    KoopaStateThrowBarrel* host = (KoopaStateThrowBarrel*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "ThrowBig");
    if (al::isStep((al::IUseNerve*)host, 8)) {
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 28.0f;
        host->mBarrels.throwNextFromJoint(vector);
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}

void KoopaStateThrowBarrelNrvThrowStart::execute(al::NerveKeeper* a1)
{
    KoopaStateThrowBarrel* host = (KoopaStateThrowBarrel*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mKoopa, "ThrowStartBig");
        host->mBarrelOffset = sKoopaBarrelOffsetStart;
        host->mBarrels.attachNextToJoint(al::getJointMtxPtr(host->mKoopa, "Head"), &host->mBarrelOffset);
    }
    if (al::isLessEqualStep((al::IUseNerve*)host, 0x19)) al::lerpVec(&host->mBarrelOffset, sKoopaBarrelOffsetStart, sKoopaBarrelOffsetEnd, al::calcNerveRate((al::IUseNerve*)host, 0x19));
    if (!al::isActionEnd(host->mKoopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateThrowBarrelNrvThrow);
}
