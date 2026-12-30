#include "Item/ItemStateMove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemKillByDeathArea.hpp"
#include "Item/ItemMoveUtil.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/ItemStateMoveNrvFall.hpp"
#include "Library/Nerve/ItemStateMoveNrvLand.hpp"
#include "Library/Nerve/ItemStateMoveNrvMove.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void ItemStateMove::appear()
{
    if (!rp::isPlayingLandAction(mActor)) {
        if (!al::isOnGround(mActor, 0)) {
            al::setNerve((al::LiveActor*)this, &sItemStateMoveNrvFall);
        } else {
            al::setNerve((al::LiveActor*)this, &sItemStateMoveNrvMove);
        }
    } else {
        al::setNerve((al::LiveActor*)this, &sItemStateMoveNrvLand);
    }
    al::invalidateClipping(mActor);
    al::onDrawClipping(mActor);
    al::onCollide(mActor);
    mIsDead = false;
}

bool rp::isPlayingLandAction(al::LiveActor* actor)
{
    return al::isEqualSubString(al::getPlayingSklAnimName(actor, 0), "Land");
}

ItemStateMove::ItemStateMove(al::LiveActor* actor, ItemMoveParam* param)
{
    mActor = actor;
    mParam = param;
    initNerve(&sItemStateMoveNrvMove, 0);
}

void ItemStateMoveNrvFall::execute(al::NerveKeeper* a1)
{
    ItemStateMove* host = (ItemStateMove*)a1->mHost;
    if (al::isOnGround(host->mActor, 4)) {
        al::setNerve((al::LiveActor*)host, &sItemStateMoveNrvLand);
        return;
    }
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Move");
    rp::updateItemMove(host->mActor, host->mParam);
}

void ItemStateMoveNrvLand::execute(al::NerveKeeper* a1)
{
    ItemStateMove* host = (ItemStateMove*)a1->mHost;
    if (!rp::killItemByFloorCode(host->mActor)) {
        if (!al::isOnGround(host->mActor, 4)) {
            al::setNerve((al::LiveActor*)host, &sItemStateMoveNrvFall);
            return;
        }
        if (al::isFirstStep((al::IUseNerve*)host)) {
            if (rp::killItemByDeathArea(host->mActor)) return;
            al::tryStartAction(host->mActor, "Land");
        }
        rp::updateItemMove(host->mActor, host->mParam);
        if (al::isActionEnd(host->mActor)) al::setNerve((al::LiveActor*)host, &sItemStateMoveNrvMove);
    }
}

void ItemStateMoveNrvMove::execute(al::NerveKeeper* a1)
{
    ItemStateMove* host = (ItemStateMove*)a1->mHost;
    if (rp::killItemByFloorCode(host->mActor)) return;
    if (!al::isOnGround(host->mActor, 4)) {
        al::setNerve((al::LiveActor*)host, &sItemStateMoveNrvFall);
        return;
    }
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Move");
    rp::updateItemMove(host->mActor, host->mParam);
}
