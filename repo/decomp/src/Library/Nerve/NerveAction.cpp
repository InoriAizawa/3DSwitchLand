#include "Library/Nerve/NerveAction.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

// Adds itself to the list of the collector that is being filled.
al::NerveAction::NerveAction()
{
    mNext = NULL;
    alNerveFunction::NerveActionCollector* sNerveActionCollector2 = sNerveActionCollector;
    if (!sNerveActionCollector2->mFirstAction) {
        sNerveActionCollector2->mFirstAction = this;
        sNerveActionCollector2->mLastAction = this;
    } else {
        sNerveActionCollector2->mLastAction->mNext = this;
        sNerveActionCollector2->mLastAction = this;
    }
    sNerveActionCollector2->mActionNum++;
}
