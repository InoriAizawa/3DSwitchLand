#include "Library/Nerve/SuperLeafNrvPopUpFront.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/SuperLeaf.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperLeafNrvFallLeaf.hpp"
#include "Library/Nerve/SuperLeafNrvPopUpAbove.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void SuperLeafNrvPopUpFront::execute(al::NerveKeeper* a1)
{
    SuperLeaf* host = (SuperLeaf*)a1->mHost;
    al::updateNerveState(host);
    if (!rp::isEndItemPopUp(host)) return;
    al::setNerve(host, &sSuperLeafNrvFallLeaf);
}
