#include "Library/Nerve/TreeAPlayerBinderNrvHandStandWait.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Input/PadHoldDown.hpp"
#include "Input/PadHoldUp.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandEnd.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandJump.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandTurn.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/TreeA.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void TreeAPlayerBinderNrvHandStandWait::execute(al::NerveKeeper* a1)
{
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) rp::startPuppetAction(host->mPuppet, sead::SafeString("TreeHandStandWait"));
    if (rp::isPadTriggerJump(0)) {
        rp::setPuppetAnimRate(host->mPuppet, 1.0f);
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvHandStandJump);
        return;
    }
    if (rp::isPadHoldLeft(0) || rp::isPadHoldRight(0)) {
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvHandStandTurn);
        return;
    }
    if (!rp::isActorUpsideDown(host->mTree)) {
        if (rp::isPadHoldDown(0)) goto L33;
    } else if (rp::isPadHoldUp(0)) {
        goto L33;
    }
    return;
L33:;
    al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvHandStandEnd);
}
