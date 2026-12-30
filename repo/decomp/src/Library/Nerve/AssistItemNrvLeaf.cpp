#include "Library/Nerve/AssistItemNrvLeaf.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/AssistItem.hpp"
#include "Library/Nerve/AssistItemNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void AssistItemNrvLeaf::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((AssistItem*)a1->mHost, &sAssistItemNrvWait);
}
