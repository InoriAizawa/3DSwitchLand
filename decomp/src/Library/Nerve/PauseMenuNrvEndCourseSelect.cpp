#include "Library/Nerve/PauseMenuNrvEndCourseSelect.hpp"

#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/PauseMenu.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PauseMenuNrvEndCourseSelect::execute(al::NerveKeeper* a1)
{
    PauseMenu* host = (PauseMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        host->mButtonGroup->pause();
        host->mUpperLayout->end();
    }
    if (host->mConfirmWindow->mIsAlive) return;
    host->kill();
}
