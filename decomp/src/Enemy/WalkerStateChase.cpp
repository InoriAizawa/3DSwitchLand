#include "Enemy/WalkerStateChase.hpp"

#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateChaseNrvChase.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void WalkerStateChase::appear()
{
    mLostStep = 0;
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sWalkerStateChaseNrvChase);
}

WalkerStateChase::WalkerStateChase(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateChaseParam* chaseParam, bool isEndWhenLost)
{
    mActor = actor;
    mFront = front;
    mChaseParam = chaseParam;
    mParam = param;
    mIsEndWhenLost = isEndWhenLost;
    mLostStep = 0;
    if (!chaseParam) mChaseParam = &sWalkerStateChaseParam;
    initNerve(&sWalkerStateChaseNrvChase, 0);
}
