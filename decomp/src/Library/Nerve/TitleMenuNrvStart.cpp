#include "Library/Nerve/TitleMenuNrvStart.hpp"

#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/TitleMenu.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void TitleMenuNrvStart::execute(al::NerveKeeper* a1)
{
    TitleMenu* host = (TitleMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtons);
    if (!al::isFirstStep(host)) return;
    al::startPaneGroupAnim(host, "InOut", "End", 0);
}
