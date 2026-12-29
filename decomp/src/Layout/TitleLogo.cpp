#include "Layout/TitleLogoParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/TitleLogo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/TitleLogoNrvAppear.hpp"
#include "Library/Nerve/TitleLogoNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void TitleLogo::kill()
{
    al::LayoutActor::kill();
    unk2D = 0;
}

void TitleLogo::appear()
{
    al::LayoutActor::appear();
    al::startPaneGroupAnim(this, "TitleLogo", "Appear", 0);
    al::setNerve((al::LiveActor*)this, &sTitleLogoNrvAppear);
    unk2D = 1;
}

bool TitleLogo::isAppeared()
{
    return !mIsAlive || unk2D == 0 ? 0 : 1;
}

TitleLogo::TitleLogo(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\136\203\103\203\147\203\213:\217\343\211\346\226\312" /* タイトル:上画面 */)
{
    unk2D = 0;
    initNerve(&sTitleLogoNrvAppear, 0);
    al::initLayoutActor(this, info, "TitleLogo", NULL);
    al::createPaneGroup(this, "TitleLogo", 1);
}

void TitleLogoNrvWait::execute(al::NerveKeeper* a1)
{
    TitleLogo* host = (TitleLogo*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startPaneGroupAnim(host, "TitleLogo", "Wait", 0);
}

void TitleLogoNrvAppear::execute(al::NerveKeeper* a1)
{
    TitleLogo* host = (TitleLogo*)a1->mHost;
    al::isFirstStep(host);
    if (!al::isPaneGroupAnimEnd(host, "TitleLogo", 0)) return;
    al::setNerve((al::LiveActor*)host, &sTitleLogoNrvWait);
}
