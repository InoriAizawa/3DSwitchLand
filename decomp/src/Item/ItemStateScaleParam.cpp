#include "Item/ItemStateScaleParam.hpp"

#include "Boss/Bunbun.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ItemStateScaleNrvReaction.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

ItemStateScaleParam::ItemStateScaleParam()
{
    mScaleMax = 1.8f;
    mReactionVelocity = 0.06f;
    mReactionSpring = 0.12f;
    mAppearSteps = 0x14;
    mSpring = 0.2f;
    mDamping = 0.91f;
    mScaleMin = 0.2f;
    mReactionDamping = 0.91f;
    mAppearScaleStart = 0.25f;
}

void Bunbun::startScaleReaction()
{
    mScaleState->startReaction();
}

void ItemStateScale::startReaction()
{
    al::setNerve((al::LiveActor*)this, &sItemStateScaleNrvReaction);
}
