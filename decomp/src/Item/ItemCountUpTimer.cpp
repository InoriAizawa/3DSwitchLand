#include "Item/ItemCountUpTimer.hpp"

#include "Enemy/PooSpanner.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterTimeLimitAddTime.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/GameCountUp.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/ItemCountUpTimerNrvAppear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemCountUpTimer::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "TimerClockSmall", "CountUp");
    void* p = operator new(64);
    if (p) {
        new (p) GameCountUp(*info.mLayoutInitInfo);
        field<s32>(p, 0x0) = (s32)data_003C9EF4;
        field<s32>(p, 0x4) = (s32)data_003C9F30;
        field<s32>(p, 0x8) = (s32)data_003C9F44;
    }
    mCountUp = (GameCountUp*)p;
    al::initNerve(this, &sItemCountUpTimerNrvAppear, 0);
    al::invalidateClipping(this);
    makeActorDead();
}

void ItemCountUpTimer::appear()
{
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    mStartTrans.z = vector3f->z;
    mStartTrans.x = x;
    mStartTrans.y = y;
    al::calcQuatFaceToCamera(&mStartQuat, sead::Vector3f::ey);
    al::LiveActor::appear();
    al::setNerve(this, &sItemCountUpTimerNrvAppear);
}

void ItemCountUpTimerNrvAppear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f trans;
    sead::Vector3f countUpPos;
    sead::Vector3f vector;
    ItemCountUpTimer* host = (ItemCountUpTimer*)a1->mHost;
    f32 height = al::calcNerveEaseValue(host, 0xF, 100.0f, 250.0f);
    f32 degree = al::calcNerveEaseValue(host, 6, -180.0f, 0.0f);
    if (al::isFirstStep(host)) {
        al::startHitReactionAppear(host);
        rp::addStageTime(0xA);
    }
    al::setQuatRotatedYDirDegree(host, host->mStartQuat, degree);
    vector3.setMul(sead::Vector3f::ey, height);
    vector2 = vector3;
    vector5.setAdd(host->mStartTrans, vector2);
    trans = vector5;
    al::setTrans(host, trans);
    if (al::isGreaterEqualStep(host, 0xF)) {
        al::startHitReactionEnd(host);
        GameCountUp* countUp = host->mCountUp;
        sead::Vector3f* vector3f = &al::getTrans(host);
        vector.setMul(sead::Vector3f::ey, 0.0f);
        vector6 = vector;
        vector4.setAdd(*vector3f, vector6);
        countUpPos = vector4;
        countUp->start(0xA, countUpPos, false, 0.0f);
        host->kill();
    }
}

ItemCountUpTimer::ItemCountUpTimer(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCountUp = NULL;
    mStartQuat = *&sead::Quatf::unit;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mStartTrans.z = sead::Vector3f::zero.z;
    mStartTrans.x = x5;
    mStartTrans.y = y;
}
