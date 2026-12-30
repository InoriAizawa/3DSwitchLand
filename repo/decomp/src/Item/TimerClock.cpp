#include "Item/TimerClock.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/CounterTimeLimitAddTime.hpp"
#include "Layout/GameCountUp.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/TimerClockNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void TimerClock::endClipped()
{
    al::LiveActor::endClipped();
    al::tryEmitEffect(&((al::IUseEffectKeeper&)*this), "TimerClock", NULL);
}

bool TimerClock::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v;
    if (!rp::isMsgItemGet(msg)) {
        v = al::isMsg35(msg);
        if (!v) return v;
    }
    kill();
    v = true;
    return v;
}

void TimerClock::startClipped()
{
    al::LiveActor::startClipped();
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "TimerClock");
}

void TimerClock::init(const al::ActorInitInfo& info)
{
    sead::Vector3f shadowSize;
    s32 shadowLength;
    f32 y;
    if (!al::isObjectName(info, "TimerClock100")) {
        al::initActorWithArchiveName(this, info, "TimerClockSmall", NULL);
        mTime = 0xA;
    } else {
        al::initActorWithArchiveName(this, info, "TimerClock", NULL);
    }
    shadowLength = -1;
    if (al::tryGetArg2(&shadowLength, info)) {
        sead::Vector3f* vector3f = al::getShadowSize(this, 0);
        f32 x9 = vector3f->x;
        y = vector3f->y;
        shadowSize.z = vector3f->z;
        shadowSize.x = x9;
        shadowSize.y = y;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
    }
    f32* height = &al::getTransPtr(this)->y;
    *height += 100.0f;
    al::initNerve(this, &sTimerClockNrvWait, 0);
    void* p2 = operator new(64);
    if (p2) {
        new (p2) GameCountUp(*info.mLayoutInitInfo);
        field<s32>(p2, 0x8) = (s32)data_003C9F44;
        field<s32>(p2, 0x4) = (s32)data_003C9F30;
        field<s32>(p2, 0x0) = (s32)data_003C9EF4;
    }
    mCountUp = (GameCountUp*)p2;
    makeActorAppeared();
}

void TimerClock::kill()
{
    rp::addStageTime(mTime);
    al::startHitReactionGet(this);
    al::LiveActor::kill();
    GameCountUp* countUp = mCountUp;
    sead::Vector3f* vector3f = &al::getTrans(this);
    countUp->start(mTime, *vector3f, false, 50.0f);
}

TimerClock::TimerClock(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mCountUp = NULL;
    mTime = 0x64;
    mClippingCenter = *&sead::Vector3f::zero;
}

void TimerClock::initAfterPlacement()
{
    sead::Vector3f* vector3f = al::getShadowSize(this, 0);
    al::expandClippingRadiusToGround(this, &mClippingCenter, vector3f->y);
}

void TimerClockNrvWait::execute(al::NerveKeeper* a1)
{
    al::addRotateY((TimerClock*)a1->mHost, 4.0f);
}
