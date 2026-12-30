#include "Library/Nerve/ItemStateScaleNrvReaction.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ItemStateScaleNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

// Ends the spring when the scale is 1 and hardly moves any more.
bool ItemStateScale::tryEndSpring()
{
    f32 distanceToOne = 1.0f - mScale.y;
    if (!(distanceToOne > 0.0f)) distanceToOne = -distanceToOne;
    if (distanceToOne < 0.001f) {
        f32 absVelocityY = mVelocityY;
        if (!(absVelocityY > 0.0f)) absVelocityY = -absVelocityY;
        if (absVelocityY < 0.001f) {
            mVelocityY = 0.0f;
            mScale.x = 1.0f;
            mScale.y = 1.0f;
            mScale.z = 1.0f;
            al::setNerve((al::LiveActor*)this, &sItemStateScaleNrvWait);
            return true;
        }
    }
    return false;
}

void ItemStateScaleNrvReaction::execute(al::NerveKeeper* a1)
{
    ItemStateScale* host = (ItemStateScale*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mVelocityY = 0.0f;
        host->mScale.x = 1.0f;
        host->mScale.y = 1.0f;
        host->mScale.z = 1.0f;
        host->mVelocityY = host->mParam->mReactionVelocity;
    }
    f32* reactionParam = &host->mParam->mReactionSpring;
    host->updateSpring(*reactionParam, reactionParam[1]);
    host->tryEndSpring();
}
