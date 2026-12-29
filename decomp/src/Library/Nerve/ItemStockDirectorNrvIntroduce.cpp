#include "Library/Nerve/ItemStockDirectorNrvIntroduce.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEnd.hpp"
#include "Library/Nerve/ItemStockDirectorNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/SceneUtil.hpp"

void ItemStockDirectorNrvIntroduce::execute(al::NerveKeeper* a1)
{
    ItemStockDirector* host = (ItemStockDirector*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::startMessageWindow("PatapataWing", "PatapataWing_Introduce", false);
        rp::invalidateGuideView3D();
        host->mWipeLower->startClose(-1);
    }
    if (rp::isMessageWindowAlive()) return;
    host->mWipeLower->startOpen(-1);
    rp::validateGuideView3D();
    al::setNerve((al::LiveActor*)host, &sItemStockDirectorNrvWait);
}
