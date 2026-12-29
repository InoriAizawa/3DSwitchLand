#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvEndClear.hpp"
#include "Library/Nerve/ProductStateStageNrvEndGameOver.hpp"
#include "Library/Nerve/ProductStateStageNrvEndGameOverEnd.hpp"
#include "Library/Nerve/ProductStateStageNrvEndGoBackCourseSelect.hpp"
#include "Library/Nerve/ProductStateStageNrvEndGoBackTitle.hpp"
#include "Library/Nerve/ProductStateStageNrvEndLastClear.hpp"
#include "Library/Nerve/ProductStateStageNrvEndWorldWarp.hpp"
#include "Library/Nerve/ProductStateStageNrvPlay.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "System/StaticInitializersCounterMii.hpp"

bool ProductStateStage::isEndByGameOver()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateStageNrvEndGameOver);
}

bool ProductStateStage::isEndByWorldWarp()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateStageNrvEndWorldWarp);
}

bool ProductStateStage::isEndByGoBackTitle()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateStageNrvEndGoBackTitle);
}

bool ProductStateStage::isEndByGoBackCourseSelect()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateStageNrvEndGoBackCourseSelect);
}

bool ProductStateStage::isEndByGameOverEnd()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateStageNrvEndGameOverEnd);
}

bool ProductStateStage::isEnableSoftReset()
{
    bool v = al::isNerve((al::LiveActor*)this, &sProductStateStageNrvPlay);
    if (v) v = true;
    return v;
}

bool ProductStateStage::isEndByClear()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateStageNrvEndClear);
}

bool ProductStateStage::isEndByLastClear()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateStageNrvEndLastClear);
}
