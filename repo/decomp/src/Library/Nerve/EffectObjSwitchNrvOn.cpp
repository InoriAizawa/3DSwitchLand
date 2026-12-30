#include "Library/Nerve/EffectObjSwitchNrvOn.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Nerve/EffectObjSwitchNrvOff.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/EffectObjSwitch.hpp"

void EffectObjSwitchNrvOn::execute(al::NerveKeeper* a1)
{
    EffectObjSwitch* host = (EffectObjSwitch*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x3C)) return;
    al::setNerve(host, &sEffectObjSwitchNrvOff);
}
