#include "Enemy/RailPointList.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/KuriboTower.hpp"
#include "Enemy/KuriboTowerChild.hpp"
#include "Enemy/KuriboTowerStack.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/RailPointQueue.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaObjEdgePos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/KuriboTowerChildNrvBlowDown.hpp"
#include "Library/Nerve/KuriboTowerChildNrvHipDropPressDown.hpp"
#include "Library/Nerve/KuriboTowerChildNrvPressDown.hpp"
#include "Library/Nerve/KuriboTowerChildNrvStacked.hpp"
#include "Library/Nerve/KuriboTowerChildNrvSurprise.hpp"
#include "Library/Nerve/KuriboTowerChildNrvWander.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/RailPoint.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D6658[];

void KuriboTower::makeActorDead()
{
    al::LiveActor::makeActorDead();
    for (s32 i = 0; mChildGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mChildGroup->mActors[i];
        actors->makeActorDead();
    }
    KuriboTowerStack* stack = mStack;
    if (stack) stack->mTopIndex = -1;
}

void KuriboTower::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    stackChildren();
}

void KuriboTower::stackChildren()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    mStack->mTopIndex = -1;
    for (s32 i = 0; mChildGroup->mActorNum > i; i++) {
        KuriboTowerStack* stack = mStack;
        al::LiveActor* actors = mChildGroup->mActors[i];
        s32 childTopIndex = stack->mTopIndex + 1;
        stack->mTopIndex = childTopIndex;
        stack->mChildren[childTopIndex] = (KuriboTowerChild*)actors;
        vector.setMul(sead::Vector3f::ey, 110.0f);
        vector3 = vector;
        vector6.setMul(vector3, (f32)i);
        vector4 = vector6;
        vector5.setAdd(al::getTrans(this), vector4);
        vector2 = vector5;
        al::setTrans(actors, vector2);
        actors->makeActorAppeared();
        al::LiveActor* liveActor = actors;
        al::offCollide(liveActor);
        s32 stackIndex = i;
        if (stackIndex >= 0) liveActor = actors;
        if (stackIndex == 0) {
            ((KuriboTowerChild*)liveActor)->becomeBottom();
        } else if (stackIndex > 0) {
            al::hideShadow(liveActor);
        }
        field<s32>(actors, 0x60) = (s32)this;
    }
}

void KuriboTower::initAfterPlacement()
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    mMtxConnector = new al::MtxConnector();
    sead::Vector3f* vector3f = &al::getGravity(this);
    f32 x13 = -vector3f->x;
    f32 x14 = -vector3f->y;
    vector4.z = -vector3f->z;
    vector4.x = x13;
    vector4.y = x14;
    vector.setMul(vector4, -150.0f);
    vector2 = vector;
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    vector6.setMul(vector4, 50.0f);
    vector5 = vector6;
    vector7.setAdd(*vector3f2, vector5);
    vector3 = vector7;
    al::attachMtxConnectorToCollision(mMtxConnector, this, vector3, vector2);
}

bool KuriboTower::isHitWall(const sead::Vector3f& pos, const sead::Vector3f& offset, const sead::Vector3f& dir, f32 height, f32 back, f32 length)
{
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    bool isHit;
    if (al::isNearZero(dir, 0.001f)) {
        isHit = false;
    } else {
        vector5 = offset;
        vector5.setMul(vector5, height);
        vector.setAdd(vector5, pos);
        vector6 = vector;
        vector8.setMul(dir, back);
        vector7 = vector8;
        vector9.setSub(vector6, vector7);
        vector3 = vector9;
        al::Triangle triangle;
        vector10.setMul(dir, back + length);
        vector4 = vector10;
        isHit = al::getFirstPolyOnArrow(&vector2, &triangle, vector3, vector4, NULL, NULL);
    }
    return isHit;
}

s32 KuriboTower::updateMaxPressedNum()
{
    s32 i = 0;
    s32 childIndex = i;
    if (mChildGroup->mActorNum > 0) {
        do {
            al::LiveActor* actors = mChildGroup->mActors[childIndex];
            if (!actors->mFlags.mIsDead && rp::isKuriboTowerChildPressed(actors)) i++;
            childIndex++;
        } while (mChildGroup->mActorNum > childIndex);
    }
    s32 maxPressedNum = mMaxPressedNum;
    s32 newMaxPressedNum = i;
    if (maxPressedNum > newMaxPressedNum) newMaxPressedNum = maxPressedNum;
    mMaxPressedNum = newMaxPressedNum;
    return newMaxPressedNum;
}

void KuriboTower::init(const al::ActorInitInfo& info)
{
    KuriboTowerChild* child;
    al::initExecutorEnemyMovement(this, info);
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::invalidateClipping(this);
    al::tryGetArg0(&mChildNum, info);
    al::tryGetArg1(&mIsCheckWall, info);
    s32 childNum = mChildNum;
    if (childNum > 0xA) childNum = 0xA;
    mChildNum = childNum;
    void* childGroup = operator new(0x14);
    if (childGroup) {
        new (childGroup) al::LiveActorGroup("KuriboTowerChildGroup", mChildNum);
        field<s32>(childGroup, 0x0) = (s32)data_003D6658;
    }
    void* p3 = childGroup;
    mChildGroup = (al::LiveActorGroup*)childGroup;
    s32 i = 0;
    if (field<s32>(childGroup, 0x8) > 0) {
        do {
            child = new KuriboTowerChild("KuriboTowerChild");
            al::initCreateActorNoPlacementInfo((al::LiveActor*)child, info);
            vcall<void>(p3, 0x0, (s32)child);
            i++;
        } while (field<s32>(p3, 0x8) > i);
    }
    void* towerStack = operator new(0x2C);
    if (towerStack) {
        s32 v25 = 0;
        field<s32>(towerStack, 0x28) = -1;
        s32 v26 = v25;
        s32 v27 = v25;
        do {
            field<s32>(towerStack, v25 * 4) = v27;
            v26 += 2;
            field<s32>(towerStack, v25 * 4 + 0x4) = v27;
            v25 += 2;
        } while (v26 < 0xA);
    }
    mStack = (KuriboTowerStack*)towerStack;
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
        mRailPoints = new RailPointList(this, 0);
    }
    makeActorAppeared();
    stackChildren();
    al::AreaObjGroup* areaObjGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
    mAreaGroup = areaObjGroup;
    if (areaObjGroup && areaObjGroup->mAreaObjNum > 0) mAreaObj = areaObjGroup->getAreaObj(0);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

KuriboTower::KuriboTower(const sead::SafeString& name)
    : al::LiveActor(name.cstr())
{
    mChildGroup = NULL;
    mStack = NULL;
    mChildNum = 3;
    mInvincibleTimer = 0;
    mMtxConnector = NULL;
    unk74 = 0;
    mRailPoints = NULL;
    mAreaGroup = NULL;
    mAreaObj = NULL;
    mAreaTrans = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mMaxPressedNum = 0;
    mNearestPos.z = z;
    mNearestPos.x = x5;
    mNearestPos.y = y;
    mIsCheckWall = false;
}

void KuriboTower::control()
{
    f32 y;
    f32 z;
    s32 i = 0;
    if (mChildGroup->mActorNum > 0) {
        while (mChildGroup->mActors[i]->mFlags.mIsClipped) {
            i++;
            if (mChildGroup->mActorNum <= i) return;
        }
        for (s32 childIndex = 0; mChildGroup->mActorNum > childIndex; childIndex++) {
            al::LiveActor* actors = mChildGroup->mActors[childIndex];
            if (actors->mFlags.mIsClipped) actors->endClipped();
        }
        bool isRail = al::isExistRail(this);
        if (isRail) {
            KuriboTowerStack* stack = mStack;
            if (stack->mTopIndex + 1 > 0) {
                KuriboTowerChild* children = stack->mChildren[0];
                if (children) {
                    al::MtxConnector* mtxConnector = mMtxConnector;
                    if (mtxConnector) {
                        sead::Vector3f* vector3f = al::getTransPtr(children);
                        mtxConnector->multVec_0026F3A8(vector3f, *vector3f);
                    }
                }
            }
        }
        for (s32 j = 0; mChildGroup->mActorNum > j; j++) {
            al::LiveActor* actors2 = mChildGroup->mActors[j];
            if (!actors2->mFlags.mIsDead) {
                bool isFallen = rp::killByDeathAreaOrFloorCode(actors2);
                if (!isFallen) {
                    actors2->movement();
                    actors2->calcAnim();
                } else {
                    removeChild(actors2);
                }
            }
        }
        s32 k = 0;
        if (mChildGroup->mActorNum > 0) {
            while (mChildGroup->mActors[k]->mFlags.mIsDead) {
                k++;
                if (mChildGroup->mActorNum <= k) goto L75;
            }
            s32 invincibleTimer = mInvincibleTimer;
            if (invincibleTimer > 0) mInvincibleTimer = invincibleTimer - 1;
            KuriboTowerStack* stack2 = mStack;
            if (stack2->mTopIndex + 1 <= 0) return;
            KuriboTowerChild* children2 = stack2->mChildren[0];
            if (!children2) return;
            sead::Vector3f* vector3f2 = &al::getTrans(children2);
            al::AreaObj* areaObj = al::tryFindAreaObj(mAreaGroup, *vector3f2);
            if (areaObj) {
                mAreaObj = areaObj;
                al::tryGetTrans(&mAreaTrans, *areaObj->mPlacementInfo);
            }
            KuriboTowerStack* stack3 = mStack;
            bool isKept = al::keepInArea(&mNearestPos, stack3->mTopIndex + 1 > 0 ? stack3->mChildren[0] : NULL, mAreaGroup, mAreaObj);
            if (!isKept || al::isInAreaObj(mAreaGroup, rp::getPlayerPos())) return;
            KuriboTowerStack* stack4 = mStack;
            (stack4->mTopIndex + 1 > 0 ? stack4->mChildren[0] : NULL)->tryStartWander();
            KuriboTowerStack* stack5 = mStack;
            (stack5->mTopIndex + 1 > 0 ? stack5->mChildren[0] : NULL)->setWanderCenter(mAreaTrans.x, mAreaTrans.y, mAreaTrans.z);
            RailPointList* railPoints = mRailPoints;
            if (!railPoints) return;
            f32 x37 = mAreaTrans.x;
            y = mAreaTrans.y;
            z = mAreaTrans.z;
            railPoints->mIsReturn = true;
            railPoints->mReturnPos.x = x37;
            railPoints->mReturnPos.y = y;
            railPoints->mReturnPos.z = z;
            return;
        }
    L75:;
        kill();
    }
}

RailPointList::RailPointList(al::LiveActor* host, s32 pointIndex)
{
    sead::Vector3f vector;
    mPointIndex = pointIndex;
    mQueue = NULL;
    mIsReturn = false;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mHost = host;
    mReturnPos.x = x;
    mReturnPos.y = y;
    mReturnPos.z = z;
    void* points = operator new(16);
    if (points) {
        field<s32>(points, 0x0) = 0;
        field<s32>(points, 0x4) = 0;
        field<s32>(points, 0x8) = 0;
        field<s32>(points, 0xC) = 0;
    }
    mQueue = (RailPointQueue*)points;
    s32 pointNum = al::getRailPointNum(host);
    if (pointNum > 0) {
        void* pointBuffer = allocFromHeap(pointNum * 0xC, NULL, 4);
        if (pointBuffer) {
            field<s32>(points, 0xC) = 0;
            field<s32>(points, 0x0) = (s32)pointBuffer;
            field<s32>(points, 0x4) = pointNum;
            field<s32>(points, 0x8) = 0;
        }
    }
    s32 i = 0;
    if (al::getRailPointNum(mHost) > 0) {
        do {
            al::calcRailPointPos(&vector, host, i);
            RailPointQueue* pointQueue = mQueue;
            s32 queueNum = pointQueue->mNum;
            if (queueNum < pointQueue->mCapacity) {
                pointQueue->mNum = queueNum + 1;
                s32 queueMax = pointQueue->mCapacity;
                sead::Vector3f* queueBuffer = pointQueue->mPoints;
                s32 queueIndex = queueNum + pointQueue->mFirst;
                if (queueIndex >= queueMax) queueIndex -= queueMax;
                s32 v7 = queueIndex * 3;
                field<s32>(queueBuffer, v7 * 4) = bits(vector.x);
                s32 v8 = (s32)((u8*)queueBuffer + v7 * 4);
                field<s32>(v8, 0x4) = bits(vector.y);
                field<s32>(v8, 0x8) = bits(vector.z);
            }
            i++;
        } while (al::getRailPointNum(mHost) > i);
    }
}

bool KuriboTowerChild::tryStartWander()
{
    if (mFlags.mIsDead || al::isNerve(this, &sKuriboTowerChildNrvPressDown) || al::isNerve(this, &sKuriboTowerChildNrvBlowDown) || al::isNerve(this, &sKuriboTowerChildNrvHipDropPressDown)) return false;
    al::setNerve(this, &sKuriboTowerChildNrvWander);
    return true;
}

bool KuriboTowerChild::tryStartSurprise()
{
    if (mFlags.mIsDead || al::isNerve(this, &sKuriboTowerChildNrvPressDown) || al::isNerve(this, &sKuriboTowerChildNrvBlowDown) || al::isNerve(this, &sKuriboTowerChildNrvHipDropPressDown)) return false;
    al::setNerve(this, &sKuriboTowerChildNrvSurprise);
    return true;
}

void KuriboTowerChild::setWanderCenter(f32 x, f32 y, f32 z)
{
    sead::Vector3f vector;
    vector.x = x;
    vector.y = y;
    vector.z = z;
    mStateWander->setWanderCenter(vector);
}

void KuriboTowerChild::becomeBottom()
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sKuriboTowerChildNrvPressDown) && !al::isNerve(this, &sKuriboTowerChildNrvBlowDown) && !al::isNerve(this, &sKuriboTowerChildNrvHipDropPressDown)) {
        al::onCollide(this);
        if (al::isNerve(this, &sKuriboTowerChildNrvStacked)) al::setNerve(this, &sKuriboTowerChildNrvWander);
    }
}

bool al::keepInArea(sead::Vector3f* nearestPos, al::LiveActor* actor, al::AreaObjGroup* group, al::AreaObj* areaObj)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (areaObj) {
        if (!group) return false;
    } else if (!areaObj) {
        return false;
    }
    if (!group->findAreaObj(al::getTrans(actor))) {
        al::calcNearestAreaObjEdgePos(nearestPos, areaObj, al::getTrans(actor));
        al::setTrans(actor, *nearestPos);
        al::setVelocityZero(actor);
    } else {
        sead::Vector3f* vector3f = &al::getVelocity(actor);
        f32 x17 = vector3f->x;
        f32 y = vector3f->y;
        f32 z = vector3f->z;
        f32 speed = __builtin_sqrtf(x17 * x17 + y * y + z * z);
        sead::Vector3f* vector3f2 = &al::getTrans(actor);
        vector3.setAdd(*vector3f2, al::getVelocity(actor));
        vector2 = vector3;
        if (group->findAreaObj(vector2)) return false;
        al::calcNearestAreaObjEdgePos(nearestPos, areaObj, vector2);
        vector.setSub(*nearestPos, al::getTrans(actor));
        f32 x39 = vector.x;
        f32 y2 = vector.y;
        f32 z2 = vector.z;
        vector4.x = x39;
        vector4.y = y2;
        vector4.z = z2;
        if (__builtin_sqrtf(x39 * x39 + y2 * y2 + z2 * z2) > speed) al::setVecLength(&vector4, speed);
        al::setVelocity(actor, vector4);
    }
    return true;
}

al::AreaObj* al::tryFindAreaObj(al::AreaObjGroup* group, const sead::Vector3f& pos)
{
    if (!group) return (al::AreaObj*)group;
    return group->findAreaObj(pos);
}

void KuriboTower::removeChild(al::LiveActor* child)
{
    al::LiveActor* liveActor;
    s32 v10;
    s32 i = 0;
    KuriboTowerStack* stack = mStack;
    s32 childNum = stack->mTopIndex + 1;
    for (;;) {
        if (childNum > i) {
            if (stack->mChildren[i] == child) break;
            i++;
            continue;
        }
        return;
    }
    KuriboTowerChild* children = NULL;
    if (childNum > i + 1) {
        KuriboTowerChild* children2 = stack->mChildren[i + 1];
        s32 j = 1;
        for (;;) {
            if (childNum <= j) goto L3F;
            if (stack->mChildren[j] == children2) break;
            j++;
        }
        if (field<s32>(stack, j * 4 - 0x4) != 0) {
            sead::Vector3f* vector3f = &al::getTrans(children2);
            KuriboTowerStack* stack2 = mStack;
            f32 y = vector3f->y;
            s32 k = 1;
            s32 v2 = stack2->mTopIndex + 1;
            for (;;) {
                if (v2 > k) {
                    if (stack2->mChildren[k] == children2) break;
                    k++;
                    continue;
                }
                liveActor = children;
            L32:;
                sead::Vector3f* vector3f2 = &al::getTrans(liveActor);
                if (!(y <= vector3f2->y + 114.6f)) goto L3F;
                al::setVelocityJump(mStack->mChildren[i + 1], 15.0f);
                goto L3F;
            }
            liveActor = (al::LiveActor*)field<s32>(stack2, k * 4 - 0x4);
            goto L32;
        }
    }
L3F:;
    al::onCollide(child);
    KuriboTowerStack* stack3 = mStack;
    s32 topIndex = stack3->mTopIndex;
    s32 aboveNum = topIndex - i;
    if (aboveNum > 0) {
        s32 moved = 0;
        s32 childIndex = i;
        if (topIndex <= i) {
            v10 = 0;
        } else {
            v10 = aboveNum & 1;
            if (v10 == 1) {
                moved = 1;
                stack3->mChildren[childIndex] = stack3->mChildren[childIndex + 1];
            }
        }
        while (stack3->mTopIndex - i > v10) {
            s32 v11 = i + moved;
            v10 += 2;
            s32 v12 = i + moved + 1;
            moved += 2;
            stack3->mChildren[v11] = stack3->mChildren[v11 + 1];
            stack3->mChildren[v12] = stack3->mChildren[v12 + 1];
        }
    }
    stack3->mChildren[stack3->mTopIndex] = children;
    stack3->mTopIndex--;
    KuriboTowerStack* stack4 = mStack;
    if (stack4->mTopIndex + 1 > 0) {
        KuriboTowerChild* children3 = stack4->mChildren[0];
        if (children3) children3->tryStartSurprise();
    }
    KuriboTowerStack* stack5 = mStack;
    if (!stack5 || stack5->mTopIndex + 1 <= 0 || i != 0) return;
    al::onCollide(stack5->mChildren[0]);
    KuriboTowerStack* stack6 = mStack;
    al::showShadow(stack6->mTopIndex + 1 > 0 ? stack6->mChildren[0] : children);
    KuriboTowerStack* stack7 = mStack;
    if (stack7->mTopIndex + 1 > 0) children = stack7->mChildren[0];
    children->becomeBottom();
}

void al::MtxConnector::multVec_0026F3A8(sead::Vector3f* out, const sead::Vector3f& pos)
{
    sead::Matrix34f matrix;
    sead::Matrix34f* parentMtx = mParentMtx;
    if (parentMtx) {
        al::multMtx(&matrix, *parentMtx, mBaseMtx);
        transformVector(out, &matrix, (sead::Vector3f*)&pos);
        return;
    }
    f32 y = pos.y;
    f32 z = pos.z;
    out->x = pos.x;
    out->y = y;
    out->z = z;
}

al::AreaObj* al::AreaObjGroup::getAreaObj(s32 index)
{
    return mAreaObjs[index];
}
