#include "Library/Nerve/FileSelectMenuNrvDelay.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvDelay::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateButtonGroup(host->mFileButtons);
    rp::updateButtonGroup(host->mInfoButtons);
    if (!al::isGreaterEqualStep(host, host->mWaitStep)) return;
    al::setNerve((al::LiveActor*)host, host->mNextNerve);
}
