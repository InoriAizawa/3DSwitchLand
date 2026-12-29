#include "Layout/PhotoLayoutEnableSkip.hpp"

#include "Layout/PhotoLayout.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoLayoutNrvWait.hpp"

bool PhotoLayout::isEnableSkip()
{
    bool isWait = al::isNerve((al::LiveActor*)this, &sPhotoLayoutNrvWait);
    if (!isWait) return isWait;
    return al::isGreaterEqualStep(this, mSkipStartFrame);
}
