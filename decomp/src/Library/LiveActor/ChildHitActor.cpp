#include "Library/LiveActor/ChildHitActor.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool ChildHitActor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mIsValidReceive) return false;
    al::LiveActor* parentActor = mParentActor;
    return parentActor->receiveMsg(msg, other, self);
}

void ChildHitActor::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mIsValidAttack) return;
    al::LiveActor* parentActor = mParentActor;
    parentActor->attackSensor(self, other);
}

ChildHitActor::ChildHitActor(const char* name, al::LiveActor* parentActor)
    : al::LiveActor(name)
{
    mIsValidAttack = true;
    mIsValidReceive = true;
    mParentActor = parentActor;
}
