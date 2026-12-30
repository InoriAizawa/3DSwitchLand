#include "Library/Nerve/AssistItemNrvAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/AssistItem.hpp"
#include "Library/Nerve/AssistItemNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void AssistItemNrvAppear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((AssistItem*)a1->mHost, &sAssistItemNrvWait);
}
