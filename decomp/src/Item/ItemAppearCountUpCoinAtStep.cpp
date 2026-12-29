#include "Item/ItemAppearCountUpCoinAtStep.hpp"

#include "Enemy/TeresaParts.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Types.hpp"

bool rp::tryAppearCountUpCoinThreeAtStep(al::LiveActor* actor, s32 step)
{
    bool isAppear = al::isStep(actor, step);
    if (isAppear) {
        rp::appearCountUpCoinThreeAbove(actor, al::getTrans(actor));
        isAppear = true;
    }
    return isAppear;
}
