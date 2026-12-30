#include "Library/Nerve/VisibleSwitchMapPartsNrvDisappear.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/VisibleSwitchMapPartsNrvOff.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/VisibleSwitchMapParts.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void VisibleSwitchMapPartsNrvDisappear::execute(al::NerveKeeper* a1)
{
    VisibleSwitchMapParts* host = (VisibleSwitchMapParts*)a1->mHost;
    if ((!al::isFirstStep(host) || al::tryStartActionIfExist(host, "Disappear")) && !al::isGreaterStep(host, 0x1E) && (!al::isExistAction(host, "Appear") || !al::isActionEnd(host))) return;
    al::setNerve(host, &sVisibleSwitchMapPartsNrvOff);
}
