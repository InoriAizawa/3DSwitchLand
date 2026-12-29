#include "Boss/KoopaStateThrowGorori.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/ThrowObjQueue.hpp"
#include "Enemy/Gorori.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KoopaStateThrowGororiNrvThrow.hpp"
#include "Library/Nerve/KoopaStateThrowGororiNrvThrowBig.hpp"
#include "Library/Nerve/KoopaStateThrowGororiNrvThrowStart.hpp"
#include "Library/Nerve/KoopaStateThrowGororiNrvThrowStartBig.hpp"
#include "Library/Nerve/KoopaStateThrowGororiNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KoopaStateThrowGorori::appear()
{
    s32 throwCount = mThrowCount;
    mIsDead = false;
    mThrowCount = throwCount + 1;
    al::setNerve((al::LiveActor*)this, &sKoopaStateThrowGororiNrvWait);
}

void KoopaStateThrowGorori::throwToPlayer(f32 speed, f32 offsetX, f32 offsetY, f32 offsetZ)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f targetTrans;
    sead::Quatf throwQuat;
    sead::Vector3f velocity;
    sead::Vector3f throwDir;
    sead::Vector3f startTrans;
    sead::Vector3f up;
    sead::Vector3f rotatedOffset;
    f32 y;
    f32 z;
    sead::Quatf* koopaQuat = &al::getQuat(mKoopa);
    f32 x5 = koopaQuat->z;
    f32 x6 = koopaQuat->y;
    f32 x7 = koopaQuat->x;
    f32 x8 = koopaQuat->w;
    f32 x9 = x5 * offsetX - x7 * offsetZ + x8 * offsetY;
    f32 x10 = x6 * offsetZ - x5 * offsetY + x8 * offsetX;
    f32 x11 = x7 * offsetY - x6 * offsetX + x8 * offsetZ;
    f32 x12 = -(x7 * offsetX) - x6 * offsetY - x5 * offsetZ;
    rotatedOffset.x = x10 * x8 - x9 * x5 + x11 * x6 - x12 * x7;
    rotatedOffset.y = x9 * x8 + x10 * x5 - x11 * x7 - x12 * x6;
    rotatedOffset.z = x9 * x7 - x10 * x6 + x11 * x8 - x12 * x5;
    vector.setAdd(al::getTrans(mKoopa), rotatedOffset);
    startTrans = vector;
    vector2.setAdd(rp::getPlayerPos(), sGororiThrowTargetOffset);
    targetTrans = vector2;
    vector3.setSub(targetTrans, startTrans);
    f32 x25 = vector3.x;
    y = vector3.y;
    z = vector3.z;
    velocity.x = x25;
    velocity.y = y;
    velocity.z = z;
    f32 distance = __builtin_sqrtf(x25 * x25 + y * y + z * z);
    if (distance > 0.0f) {
        f32 scale = speed / distance;
        velocity.x = x25 * scale;
        velocity.y = y * scale;
        velocity.z = z * scale;
    }
    al::normalize(&throwDir, velocity);
    if (al::isParallelDirection(throwDir, al::getGravity(mKoopa), 0.01f)) al::calcFrontDir(&throwDir, mKoopa);
    sead::Vector3f* vector3f = &al::getGravity(mKoopa);
    f32 x47 = -vector3f->y;
    f32 x48 = -vector3f->z;
    up.x = -vector3f->x;
    up.y = x47;
    up.z = x48;
    al::makeQuatFrontUp(&throwQuat, throwDir, up);
    mGororis.throwNext(startTrans, throwQuat, velocity);
}

KoopaStateThrowGorori::KoopaStateThrowGorori(Koopa* koopa, const al::ActorInitInfo& info)
{
    S_00125238_0* objs;
    S_00125238_0* objs2;
    Gorori* gorori_;
    Gorori* gorori2_;
    mKoopa = koopa;
    mGororis.mObjs = NULL;
    mGororis.mCapacity = 0;
    mGororis.mFirst = 0;
    mGororis.mNum = 0;
    mThrowCount = 0;
    mHoldOffset.x = 0.0f;
    mHoldOffset.y = 0.0f;
    mHoldOffset.z = 0.0f;
    void* p = allocFromHeap(0x18, NULL, 4);
    if (p) {
        mGororis.mNum = 0;
        mGororis.mObjs = (S_00125238_0*)p;
        mGororis.mCapacity = 6;
        mGororis.mFirst = 0;
    }
    gorori_ = new Gorori("\203\123\203\215\203\212" /* ゴロリ */);
    al::initCreateActorNoPlacementInfo((al::LiveActor*)gorori_, info);
    vcall<void>(gorori_, 0x18);
    s32 num = mGororis.mNum;
    s32 capacity = mGororis.mCapacity;
    s32 v8 = (s32)(gorori_ ? (u8*)gorori_ + 0x60 : NULL);
    if (num < capacity) {
        mGororis.mNum = num + 1;
        s32 capacity2 = mGororis.mCapacity;
        s32 v9 = num + mGororis.mFirst;
        if (v9 >= capacity2) v9 -= capacity2;
        mGororis.mObjs[v9].unk0 = (IThrowObj*)v8;
    }
    gorori2_ = new Gorori("\203\123\203\215\203\212" /* ゴロリ */);
    al::initCreateActorNoPlacementInfo((al::LiveActor*)gorori2_, info);
    vcall<void>(gorori2_, 0x18);
    s32 num2 = mGororis.mNum;
    s32 capacity3 = mGororis.mCapacity;
    s32 v15 = (s32)(gorori2_ ? (u8*)gorori2_ + 0x60 : NULL);
    if (num2 < capacity3) {
        mGororis.mNum = num2 + 1;
        s32 capacity4 = mGororis.mCapacity;
        s32 v16 = num2 + mGororis.mFirst;
        if (v16 >= capacity4) v16 -= capacity4;
        mGororis.mObjs[v16].unk0 = (IThrowObj*)v15;
    }
    void* gororiBig = operator new(0xF8);
    void* p7 = gororiBig;
    if (p7) {
        new (p7) Gorori("\203\123\203\215\203\212(\221\345)" /* ゴロリ(大) */);
        gororiBig = p7;
    }
    ((Gorori*)gororiBig)->setBig();
    al::initCreateActorNoPlacementInfo((al::LiveActor*)gororiBig, info);
    vcall<void>(gororiBig, 0x18);
    s32 num3 = mGororis.mNum;
    s32 capacity5 = mGororis.mCapacity;
    s32 v23 = (s32)(gororiBig ? (u8*)gororiBig + 0x60 : NULL);
    if (num3 < capacity5) {
        mGororis.mNum = num3 + 1;
        s32 capacity6 = mGororis.mCapacity;
        s32 v24 = num3 + mGororis.mFirst;
        if (v24 >= capacity6) v24 -= capacity6;
        mGororis.mObjs[v24].unk0 = (IThrowObj*)v23;
    }
    s32 num4 = mGororis.mNum;
    if (num4 == 0) {
        objs = mGororis.mObjs;
    } else {
        s32 first = mGororis.mFirst;
        s32 capacity7 = mGororis.mCapacity;
        if (capacity7 <= first) first -= capacity7;
        objs = &mGororis.mObjs[first];
    }
    if (num4 < mGororis.mCapacity) {
        mGororis.mNum = num4 + 1;
        s32 capacity8 = mGororis.mCapacity;
        IThrowObj* iThrowObj = objs->unk0;
        s32 v25 = num4 + mGororis.mFirst;
        if (v25 >= capacity8) v25 -= capacity8;
        mGororis.mObjs[v25].unk0 = iThrowObj;
    }
    s32 num5 = mGororis.mNum;
    if ((u32)num5 <= 1) {
        objs2 = mGororis.mObjs;
    } else {
        s32 capacity9 = mGororis.mCapacity;
        s32 v26 = mGororis.mFirst + 1;
        if (capacity9 <= v26) v26 -= capacity9;
        objs2 = &mGororis.mObjs[v26];
    }
    if (num5 < mGororis.mCapacity) {
        mGororis.mNum = num5 + 1;
        s32 capacity10 = mGororis.mCapacity;
        IThrowObj* iThrowObj2 = objs2->unk0;
        s32 v27 = num5 + mGororis.mFirst;
        if (v27 >= capacity10) v27 -= capacity10;
        mGororis.mObjs[v27].unk0 = iThrowObj2;
    }
    Gorori* gororiBig2 = new Gorori("\203\123\203\215\203\212(\221\345)" /* ゴロリ(大) */);
    (gororiBig2)->setBig();
    al::initCreateActorNoPlacementInfo((al::LiveActor*)gororiBig2, info);
    vcall<void>(gororiBig2, 0x18);
    s32 num6 = mGororis.mNum;
    s32 capacity11 = mGororis.mCapacity;
    s32 v34 = (s32)(gororiBig2 ? (u8*)gororiBig2 + 0x60 : NULL);
    if (num6 < capacity11) {
        mGororis.mNum = num6 + 1;
        s32 capacity12 = mGororis.mCapacity;
        s32 v35 = num6 + mGororis.mFirst;
        if (v35 >= capacity12) v35 -= capacity12;
        mGororis.mObjs[v35].unk0 = (IThrowObj*)v34;
    }
    initNerve(&sKoopaStateThrowGororiNrvWait, 0);
}

void Gorori::setBig()
{
    mIsBig = true;
}

void KoopaStateThrowGororiNrvWait::execute(al::NerveKeeper* a1)
{
    KoopaStateThrowGorori* host = (KoopaStateThrowGorori*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Wait");
    if (host->mKoopa->isPlayerInMovePointRange()) {
        host->kill();
        return;
    }
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    rp::turnToTargetDegree(host->mKoopa, *playerTrans, 2.0f);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x18)) return;
    s32 throwCount = host->mThrowCount;
    s32 v8 = (s32)(((s64)0x55555556 * throwCount) >> 32);
    s32 v9 = v8 - (v8 >> 0x1F);
    if (throwCount + (v9 - (v9 << 2)) == 0) {
        al::setNerve((al::LiveActor*)host, &sKoopaStateThrowGororiNrvThrowStartBig);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaStateThrowGororiNrvThrowStart);
}

void KoopaStateThrowGororiNrvThrow::execute(al::NerveKeeper* a1)
{
    KoopaStateThrowGorori* host = (KoopaStateThrowGorori*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Throw");
    if (al::isStep((al::IUseNerve*)host, 7)) host->throwToPlayer(24.0f, sGororiThrowOffset[0], sGororiThrowOffset[1], sGororiThrowOffset[2]);
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}

void KoopaStateThrowGororiNrvThrowBig::execute(al::NerveKeeper* a1)
{
    sead::Vector3f offset;
    KoopaStateThrowGorori* host = (KoopaStateThrowGorori*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "ThrowBig");
    if (al::isStep((al::IUseNerve*)host, 8)) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 28.0f;
        host->mGororis.throwNextFromJoint(offset);
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}

void KoopaStateThrowGororiNrvThrowStart::execute(al::NerveKeeper* a1)
{
    KoopaStateThrowGorori* host = (KoopaStateThrowGorori*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "ThrowStart");
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    rp::turnToTargetDegree(host->mKoopa, *playerTrans, 2.0f);
    if (!al::isActionEnd(host->mKoopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateThrowGororiNrvThrow);
}

void KoopaStateThrowGororiNrvThrowStartBig::execute(al::NerveKeeper* a1)
{
    KoopaStateThrowGorori* host = (KoopaStateThrowGorori*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "ThrowStartBig");
    if (al::isStep((al::IUseNerve*)host, 0xF)) {
        host->mHoldOffset = sGororiBigHoldOffsetStart;
        host->mGororis.attachNextToJoint(al::getJointMtxPtr(host->mKoopa, "Head"), &host->mHoldOffset);
    }
    if (!al::isLessEqualStep((al::IUseNerve*)host, 0x19)) {
        if (al::isGreaterEqualStep((al::IUseNerve*)host, 0x19)) host->mHoldOffset = sGororiBigHoldOffsetEnd;
    } else {
        al::lerpVec(&host->mHoldOffset, sGororiBigHoldOffsetStart, sGororiBigHoldOffsetEnd, al::calcNerveRate((al::IUseNerve*)host, 0x19));
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateThrowGororiNrvThrowBig);
}
