#include "Enemy/WalkerStateWanderParts.hpp"

#include "Enemy/WalkerStateWander.hpp"
#include "Enemy/WalkerWanderAreaTarget.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void WalkerStateWander::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sWalkerStateWanderNrvWait);
}

WalkerStateWander::WalkerStateWander(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateWanderParam* wanderParam)
{
    mActor = actor;
    mFront = front;
    mWanderArea = NULL;
    mParam = param;
    mWanderParam = wanderParam;
    initNerve(&sWalkerStateWanderNrvWait, 0);
    if (!mWanderParam) mWanderParam = &sWalkerStateWanderParamDefault;
    void* p = operator new(0x1C);
    if (p) field<f32>(p, 0x0) = 500.0f;
    mWanderArea = (WalkerWanderArea*)p;
    sead::Vector3f* vector3f = &al::getTrans(mActor);
    s32 x9 = bits(vector3f->x);
    s32 y = bits(vector3f->y);
    field<s32>(p, 0xC) = bits(vector3f->z);
    field<s32>(p, 0x4) = x9;
    field<s32>(p, 0x8) = y;
}
