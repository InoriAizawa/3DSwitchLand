#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Types.hpp"

void ItemMoveParam::setFast()
{
    mGroundFriction = 0.9f;
    mGroundFrictionInWater = 0.9f;
    mAirFrictionInWater = 0.9f;
    mAccel = 1.6f;
    mGravityAccel = 2.5f;
    mAirFriction = 0.98f;
    mAccelInWater = 0.4f;
    mGravityAccelInWater = 1.2f;
}

al::LiveActor* al::LiveActorGroup::getDeadActor()
{
    s32 i = 0;
    if (mActorNum > 0) {
        while (!mActors[i]->mFlags.mIsDead) {
            i++;
            if (mActorNum <= i) return NULL;
        }
        return mActors[i];
    }
    return NULL;
}
