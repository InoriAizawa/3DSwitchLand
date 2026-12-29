#include "Library/Nerve/TitleLogoNrvFileAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/TitleLogo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleLogoNrvFileWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void TitleLogoNrvFileAppear::execute(al::NerveKeeper* a1)
{
    TitleLogo* host = (TitleLogo*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "TitleLogo", "FileAppear", 0);
    if (!al::isPaneGroupAnimEnd(host, "TitleLogo", 0)) return;
    al::setNerve((al::LiveActor*)host, &sTitleLogoNrvFileWait);
}
