#include "Library/Nerve/AssistItemNrvPopUpFront.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Item/AssistItem.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/AssistItemNrvLeaf.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void AssistItemNrvPopUpFront::execute(al::NerveKeeper* a1)
{
    AssistItem* host = (AssistItem*)a1->mHost;
    al::updateNerveState(host);
    if (!rp::isEndItemPopUp(host)) return;
    al::setNerve(host, &sAssistItemNrvLeaf);
}
