#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Layout/ButtonDecide.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonDecideNrvDecide.hpp"
#include "Library/Nerve/ButtonDecideNrvDecideEnd.hpp"
#include "Library/Nerve/ButtonDecideNrvDisable.hpp"
#include "Library/Nerve/ButtonDecideNrvPush.hpp"
#include "Library/Nerve/ButtonDecideNrvPushOut.hpp"
#include "Library/Nerve/ButtonDecideNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"

bool ButtonDecide::isDeciding()
{
    return al::isNerve((al::LiveActor*)this, &sButtonDecideNrvDecide);
}

bool ButtonDecide::isPushed()
{
    return al::isNerve((al::LiveActor*)this, &sButtonDecideNrvPush);
}

bool ButtonDecide::isDecided()
{
    if (!al::isNerve((al::LiveActor*)this, &sButtonDecideNrvDecide) || (!al::isFirstStep((al::IUseNerve*)this) && !al::isNewNerve((al::IUseNerve*)this))) return false;
    return true;
}

bool ButtonDecide::isPushOut()
{
    return al::isNerve((al::LiveActor*)this, &sButtonDecideNrvPushOut);
}

bool ButtonDecide::isWait()
{
    return al::isNerve((al::LiveActor*)this, &sButtonDecideNrvWait);
}

bool ButtonDecide::isReleased()
{
    return al::isNerve((al::LiveActor*)this, &sButtonDecideNrvDecideEnd);
}
