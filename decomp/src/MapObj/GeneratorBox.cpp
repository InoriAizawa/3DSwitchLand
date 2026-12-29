#include "MapObj/GeneratorBox.hpp"

#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/PaneWorldCourseText.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GeneratorBoxChildNrvAppear.hpp"
#include "Library/Nerve/GeneratorBoxChildNrvBound.hpp"
#include "Library/Nerve/GeneratorBoxChildNrvDisappear.hpp"
#include "Library/Nerve/GeneratorBoxChildNrvTimeUp.hpp"
#include "Library/Nerve/GeneratorBoxNrvEmpty.hpp"
#include "Library/Nerve/GeneratorBoxNrvReaction.hpp"
#include "Library/Nerve/GeneratorBoxNrvRecover.hpp"
#include "Library/Nerve/GeneratorBoxNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GeneratorBoxChild.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "Sound/TimerSe.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void GeneratorBox::endClipped()
{
    al::LiveActor::endClipped();
    for (s32 i = 0; mChildNum > i; i++) {
        s32 v3 = (s32)((u8*)this + i * 4);
        if (field<s8>(field<s32>(v3, 0x60), 0x54) == 0) {
            s32 child = field<s32>(v3, 0x60);
            vcall<void>(child, 0x2C);
        }
    }
}

bool GeneratorBox::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (mFlags.mIsDead || mAppearNum >= mChildNum || (!al::isNerve(this, &sGeneratorBoxNrvWait) && (!al::isNerve(this, &sGeneratorBoxNrvReaction) || !al::isGreaterStep(this, 3))) || (!al::isMsgUpperPunch(msg) && (!rp::isMsgTailAttackInHeight(msg, other, self) || !al::isNerve(this, &sGeneratorBoxNrvWait)) && !al::isMsgPlayerRollingAttack(msg))) return false;
    al::setNerve(this, &sGeneratorBoxNrvReaction);
    for (s32 i = 0; mAppearNum > i; i++) {
        mChildren[i]->startBound();
    }
    s32 appearNum = mAppearNum;
    if (appearNum < mChildNum) {
        if (appearNum == 0) {
            al::invalidateClipping(this);
            mTimer = mLimitTime;
        }
        s32 appearNum2 = mAppearNum;
        mAppearNum = appearNum2 + 1;
        GeneratorBoxChild* children = mChildren[appearNum2];
        children->appear();
        if ((u32)(mTimer - 1) <= 0x63) {
            al::startMclAnim((al::LiveActor*)field<s32>(this, mAppearNum * 4 + 0x5C), "TimeUp");
            f32 x39 = al::getMclAnimFrame(mChildren[0]);
            al::setMclAnimFrame((al::LiveActor*)field<s32>(this, mAppearNum * 4 + 0x5C), x39 + 1.0f);
        }
    }
    return true;
}

void GeneratorBox::startClipped()
{
    al::LiveActor::startClipped();
    for (s32 i = 0; mChildNum > i; i++) {
        s32 v3 = (s32)((u8*)this + i * 4);
        if (field<s8>(field<s32>(v3, 0x60), 0x54) == 0) {
            s32 child = field<s32>(v3, 0x60);
            vcall<void>(child, 0x28);
        }
    }
}

void GeneratorBox::updateChildrenPose()
{
    s32 b4c[14];
    GeneratorBoxChild* firstChild = mChildren[0];
    if (firstChild) {
        al::calcUpDirByQuat((sead::Vector3f*)((s32)b4c + 0x28), this);
        sead::Vector3f* vector3f = &al::getTrans(this);
        s32 x5 = bits(vector3f->x);
        s32 y = bits(vector3f->y);
        field<s32>(b4c, 0x24) = bits(vector3f->z);
        field<s32>(b4c, 0x1C) = x5;
        field<s32>(b4c, 0x20) = y;
        sead::Vector3f* vector3f2 = &al::getScale(this);
        ((sead::Vector3f*)((s32)b4c + 16))->setMul(*(sead::Vector3f*)((s32)b4c + 0x28), vector3f2->y * mChildInterval);
        copy<3>(b4c, (void*)((s32)b4c + 16));
        ((sead::Vector3f*)((s32)b4c + 0x1C))->setAdd(*(sead::Vector3f*)((s32)b4c + 0x1C), *(sead::Vector3f*)b4c);
        al::setTrans(mChildren[0], *(sead::Vector3f*)((s32)b4c + 0x1C));
        sead::Quatf* quatf = al::getQuatPtr(firstChild);
        sead::Quatf* quatf2 = &al::getQuat(this);
        f32 w = quatf2->w;
        copy<3>(quatf, quatf2);
        quatf->w = w;
        GeneratorBoxChild* child = mChildren[0];
        for (;;) {
            GeneratorBoxChild* nextChild = child->mNextChild;
            if (!nextChild || !child) break;
            sead::Vector3f* vector3f3 = &al::getTrans(child);
            s32 x25 = bits(vector3f3->x);
            s32 y2 = bits(vector3f3->y);
            field<s32>(b4c, 0x18) = bits(vector3f3->z);
            field<s32>(b4c, 0x10) = x25;
            field<s32>(b4c, 0x14) = y2;
            al::calcUpDirByQuat((sead::Vector3f*)((s32)b4c + 0x28), child);
            sead::Vector3f* vector3f4 = &al::getScale(this);
            ((sead::Vector3f*)((s32)b4c + 0x1C))->setMul(*(sead::Vector3f*)((s32)b4c + 0x28), vector3f4->y * mChildInterval);
            copy<3>((void*)((s32)b4c + 4), (void*)((s32)b4c + 0x1C));
            ((sead::Vector3f*)((s32)b4c + 16))->setAdd(*(sead::Vector3f*)((s32)b4c + 16), *(sead::Vector3f*)((s32)b4c + 4));
            al::setTrans(nextChild, *(sead::Vector3f*)((s32)b4c + 16));
            sead::Quatf* quatf3 = al::getQuatPtr(nextChild);
            sead::Quatf* quatf4 = &al::getQuat(child);
            child = nextChild;
            *quatf3 = *quatf4;
        }
    }
}

void GeneratorBox::initAfterPlacement()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f upDir;
    sead::Vector3f rayStart;
    sead::Vector3f rayDir;
    sead::Vector3f vector;
    mMtxConnector = new al::MtxConnector();
    al::calcUpDirByQuat(&upDir, this);
    vector.setMul(upDir, -150.0f);
    rayDir = vector;
    sead::Vector3f* vector3f = &al::getTrans(this);
    vector3.setMul(upDir, 50.0f);
    vector2 = vector3;
    vector4.setAdd(*vector3f, vector2);
    rayStart = vector4;
    al::attachMtxConnectorToCollision(mMtxConnector, this, rayStart, rayDir);
}

void GeneratorBox::init(const al::ActorInitInfo& info)
{
    f32 shadowScale;
    sead::Vector3f shadowSize;
    sead::Vector3f scaledShadowSize;
    const char* objectName;
    sead::Vector3f vector;
    f32 x;
    f32 y;
    al::initActor(this, info);
    al::initNerve(this, &sGeneratorBoxNrvWait, 0);
    al::tryGetArg0(&mChildNum, info);
    al::tryGetArg1(&mLimitTime, info);
    sead::Vector3f* vector3f = al::getShadowSize(this, "Body");
    f32 x9 = vector3f->x;
    f32 z = vector3f->z;
    shadowSize.y = vector3f->y;
    shadowSize.z = z;
    shadowSize.x = x9;
    if (al::tryGetArg4(&shadowSize.y, info)) al::setShadowSize(this, "Body", shadowSize);
    if (al::tryGetArg5(&shadowScale, info)) {
        vector.setMul(shadowSize, shadowScale * 0.01f);
        y = vector.y;
        f32 z2 = vector.z;
        scaledShadowSize.x = vector.x;
        scaledShadowSize.y = y;
        scaledShadowSize.z = z2;
        al::setShadowSize(this, "Body", scaledShadowSize);
    }
    if ((u32)mChildNum > 0x14) mChildNum = 0x14;
    objectName = NULL;
    if (!al::tryGetObjectName(&objectName, info)) {
        kill();
        return;
    }
    sead::FormatFixedSafeString<64> childName(objectName);
    childName.append("Child");
    s32 isSmall = 1;
    if (!childName.isEqual("GeneratorBoxSmallChild")) isSmall = 0;
    s32 i = 0;
    if (isSmall != 0) mChildInterval = 100.0f;
    s32 childNum = mChildNum;
    if (childNum > 0) {
        do {
            void* p2 = operator new(0x68);
            void* p3 = p2;
            if (p3) {
                new (p3) GeneratorBoxChild("GeneratorBoxChild");
                p2 = p3;
            }
            mChildren[i] = (GeneratorBoxChild*)p2;
            al::ByamlIter byamlIter;
            al::ActorInitInfo shadowSize2;
            shadowSize2.initViewIdHost(&byamlIter, info);
            s32 v26 = (s32)((u8*)this + i * 4);
            ((GeneratorBoxChild*)field<s32>(v26, 0x60))->initChild(shadowSize2, "GeneratorBoxChild");
            i++;
            field<s32>(field<s32>(v26, 0x60), 0x60) = (s32)this;
            childNum = mChildNum;
        } while (childNum > i);
    }
    s32 j = 0;
    if (childNum - 1 > 0) {
        do {
            mChildren[j]->mNextChild = mChildren[j + 1];
            j++;
        } while (mChildNum - 1 > j);
    }
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    al::setClippingInfo(this, NULL, 200.0f + mChildInterval * (f32)mChildNum);
    updateChildrenPose();
    makeActorAppeared();
}

void GeneratorBox::kill()
{
    al::LiveActor::kill();
    for (s32 i = 0; mChildNum > i; i++) {
        GeneratorBoxChild* children = mChildren[i];
        children->kill();
    }
}

void GeneratorBox::control()
{
    if (al::isExistRail(this)) {
        al::MtxConnector* mtxConnector = mMtxConnector;
        sead::Vector3f* vector3f = al::getTransPtr(this);
        mtxConnector->multVec_0026F3A8(vector3f, *vector3f);
    }
    updateChildrenPose();
    s32 timer = mTimer;
    if (timer <= 0) return;
    mTimer = timer - 1;
    if (timer == 1) {
        al::setNerve(this, &sGeneratorBoxNrvRecover);
        return;
    }
    if (timer - 1 == 0x64) {
        al::startMclAnim(this, "TimeUp");
        for (s32 i = 0; mAppearNum > i; i++) {
            mChildren[i]->tryStartTimeUp();
        }
        for (s32 j = 0; mAppearNum > j; j++) {
            s32 v11 = (s32)((u8*)this + j * 4);
            al::startMclAnim((al::LiveActor*)field<s32>(v11, 0x60), "TimeUp");
            al::setMclAnimFrame((al::LiveActor*)field<s32>(v11, 0x60), 0.0f);
        }
    }
    if (mTimer <= 0x5A) {
        rp::holdTimerSe(true);
        return;
    }
    rp::holdTimerSe(false);
}

GeneratorBox::GeneratorBox(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mAppearNum = 0;
    mChildNum = 5;
    mMtxConnector = NULL;
    unkBC = 0;
    mTimer = 0;
    mLimitTime = 0x12C;
    s32 v2 = 1;
    s32 v3 = v2;
    mChildInterval = 200.0f;
    mChildren[0] = NULL;
    do {
        mChildren[v3] = NULL;
        v2 += 2;
        mChildren[v3 + 1] = NULL;
        v3 += 2;
    } while (mChildNum > v2);
}

void GeneratorBoxChild::startBound()
{
    if (al::isNerve(this, &sGeneratorBoxChildNrvBound)) return;
    al::setNerve(this, &sGeneratorBoxChildNrvBound);
}

void GeneratorBoxChild::initChild(const al::ActorInitInfo& info, const char* archiveName)
{
    al::initActorWithArchiveName(this, info, archiveName, NULL);
    al::initNerve(this, &sGeneratorBoxChildNrvAppear, 0);
    makeActorDead();
}

void GeneratorBoxChild::startDisappear()
{
    if (al::isNerve(this, &sGeneratorBoxChildNrvDisappear)) return;
    al::setNerve(this, &sGeneratorBoxChildNrvDisappear);
}

bool GeneratorBoxChild::tryStartTimeUp()
{
    if (al::isNerve(this, &sGeneratorBoxChildNrvTimeUp) || al::isNerve(this, &sGeneratorBoxChildNrvAppear) || al::isNerve(this, &sGeneratorBoxChildNrvBound)) return false;
    al::setNerve(this, &sGeneratorBoxChildNrvTimeUp);
    return true;
}

void GeneratorBoxNrvWait::execute(al::NerveKeeper* a1)
{
    GeneratorBox* host = (GeneratorBox*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        s32 appearNum = host->mAppearNum;
        if (appearNum == host->mChildNum) {
            al::setNerve(host, &sGeneratorBoxNrvEmpty);
            return;
        }
        if ((u32)(host->mTimer - 1) > 0x63) {
            s32 i = 0;
            if (appearNum > 0) {
                do {
                    s32 v4 = (s32)((u8*)host + i * 4);
                    al::startMclAnim((al::LiveActor*)field<s32>(v4, 0x60), "Wait");
                    al::setMclAnimFrame((al::LiveActor*)field<s32>(v4, 0x60), 0.0f);
                    i++;
                } while (host->mAppearNum > i);
            }
        }
    }
    if (!al::isExistRail(host)) return;
    al::syncRailTrans(host);
}

void GeneratorBoxNrvEmpty::execute(al::NerveKeeper* a1)
{
    GeneratorBox* host = (GeneratorBox*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Empty");
}

void GeneratorBoxNrvReaction::execute(al::NerveKeeper* a1)
{
    GeneratorBox* host = (GeneratorBox*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (al::isExistRail(host)) al::syncRailTrans(host);
    if (!al::isGreaterStep(host, 0xA)) return;
    al::setNerve(host, &sGeneratorBoxNrvWait);
}

void GeneratorBoxNrvRecover::execute(al::NerveKeeper* a1)
{
    GeneratorBox* host = (GeneratorBox*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Recover");
        rp::startTimeUpSe();
        for (s32 i = 0; host->mChildNum > i; i++) {
            host->mChildren[i]->startDisappear();
        }
        host->mAppearNum = 0;
        al::validateClipping(host);
    }
    if (al::isExistRail(host)) al::syncRailTrans(host);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGeneratorBoxNrvWait);
}
