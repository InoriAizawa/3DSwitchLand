#include "Effect/EffectObjBreathBubble.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/EffectObjBreathBubbleNrvBubble.hpp"
#include "Library/Nerve/EffectObjBreathBubbleNrvRipple.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EffectObjBreathBubble::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::setNerve(this, &sEffectObjBreathBubbleNrvBubble);
}

void EffectObjBreathBubble::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTRSV(this);
    al::initActorSRT(this, info);
    al::initActorEffectKeeper(this, info, "EffectObjBreathBubble");
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "Bubble", &mEffectPos);
    al::initExecutorMapObjMovement(this, info);
    al::initNerve(this, &sEffectObjBreathBubbleNrvBubble, 0);
    makeActorDead();
}

void EffectObjBreathBubbleNrvBubble::execute(al::NerveKeeper* a1)
{
    ((EffectObjBreathBubble*)a1->mHost)->exeBubble();
}

void EffectObjBreathBubbleNrvRipple::execute(al::NerveKeeper* a1)
{
    ((EffectObjBreathBubble*)a1->mHost)->exeRipple();
}

EffectObjBreathBubble::EffectObjBreathBubble(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 effectX = sead::Vector3f::zero.x;
    f32 effectY = sead::Vector3f::zero.y;
    f32 effectZ = sead::Vector3f::zero.z;
    mWaterArea = NULL;
    mEffectPos.x = effectX;
    mEffectPos.y = effectY;
    mEffectPos.z = effectZ;
}
