#include "Library/Nerve/ButtonBackNrvEnd.hpp"

#include "Demo/DemoPlayerParts.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void ButtonBackNrvEnd::execute(al::NerveKeeper* a1)
{
    ButtonBack* host = (ButtonBack*)a1->mHost;
    rp::updateButtonGroup(host->mButton);
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "ButtonBack", "End", 0);
        host->mButton->pause();
    }
    if (!al::isPaneGroupAnimEnd(host, "ButtonBack", 0)) return;
    host->kill();
}
