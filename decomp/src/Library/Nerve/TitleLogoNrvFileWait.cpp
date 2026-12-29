#include "Library/Nerve/TitleLogoNrvFileWait.hpp"

#include "Layout/TitleLogo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void TitleLogoNrvFileWait::execute(al::NerveKeeper* a1)
{
    TitleLogo* host = (TitleLogo*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startPaneGroupAnim(host, "TitleLogo", "FileWait", 0);
}
