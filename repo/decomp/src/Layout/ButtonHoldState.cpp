#include "Layout/ButtonHold.hpp"
#include "Layout/ButtonHoldParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonHoldNrvDisable.hpp"
#include "Library/Nerve/ButtonHoldNrvPush.hpp"
#include "Library/Nerve/ButtonHoldNrvPushByCode.hpp"
#include "Library/Nerve/ButtonHoldNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"

bool ButtonHold::isDeciding()
{
    return false;
}

bool ButtonHold::isDisabled()
{
    return al::isNerve((al::LiveActor*)this, &sButtonHoldNrvDisable);
}

bool ButtonHold::isPushed()
{
    bool isPush;
    if (!al::isNerve((al::LiveActor*)this, &sButtonHoldNrvPush)) {
        isPush = al::isNerve((al::LiveActor*)this, &sButtonHoldNrvPushByCode);
        if (!isPush) return isPush;
    }
    isPush = true;
    return isPush;
}

bool ButtonHold::isWait()
{
    return al::isNerve((al::LiveActor*)this, &sButtonHoldNrvWait);
}
