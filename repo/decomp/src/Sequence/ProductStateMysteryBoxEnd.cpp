#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvEndGameOver.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvEndGameOverEnd.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvEndMiss.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvPlay.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

bool ProductStateMysteryBox::isEndByGameOver()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateMysteryBoxNrvEndGameOver);
}

bool ProductStateMysteryBox::isEndByGameOverEnd()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateMysteryBoxNrvEndGameOverEnd);
}

bool ProductStateMysteryBox::isEnableSoftReset()
{
    bool v = al::isNerve((al::LiveActor*)this, &sProductStateMysteryBoxNrvPlay);
    if (v) v = true;
    return v;
}

bool ProductStateMysteryBox::isEndByMiss()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateMysteryBoxNrvEndMiss);
}
