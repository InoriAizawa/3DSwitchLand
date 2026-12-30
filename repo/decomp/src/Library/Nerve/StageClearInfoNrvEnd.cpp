#include "Library/Nerve/StageClearInfoNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageClearInfoNrvHide.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeCurtainNrvOpenResult.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/StaticInitializersCounterMii.hpp"

void WipeCurtain::startOpenResult()
{
    al::setNerve((al::LiveActor*)this, &sWipeCurtainNrvOpenResult);
}

void StageClearInfoNrvEnd::execute(al::NerveKeeper* a1)
{
    StageClearInfo* host = (StageClearInfo*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mWipeCurtain->startOpenResult();
        host->mWipeCurtainLower->startOpen(-1);
        al::startLayoutAnim(host->mCoinCounter, "ResultEnd");
        al::startLayoutAnim(host->mTimeCounter, "ResultEnd");
    }
    WipeCurtain* wipeCurtain = host->mWipeCurtain;
    if (wipeCurtain->mIsAlive || host->mWipeCurtainLower->mIsAlive) return;
    wipeCurtain->kill();
    al::WipeSimple* wipeCurtainLower = host->mWipeCurtainLower;
    wipeCurtainLower->kill();
    al::setNerve((al::LiveActor*)host, &sStageClearInfoNrvHide);
}
