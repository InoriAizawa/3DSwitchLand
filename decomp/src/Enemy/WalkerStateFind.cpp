#include "Enemy/WalkerStateFind.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void WalkerStateFind::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sWalkerStateFindNrvFind);
}

WalkerStateFind::WalkerStateFind(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateFindParam* findParam)
{
    mActor = actor;
    mFront = front;
    mParam = param;
    mFindParam = findParam;
    initNerve(&sWalkerStateFindNrvFind, 0);
    if (!mFindParam) mFindParam = &sWalkerStateFindParamDefault;
}
