#include "Library/Nerve/FileSelectMenuNrvCancelCopy.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectMenuParts.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/SystemMessagePane.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvAppear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvCancelCopy::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->setActive(false, false);
        host->mFiles[0]->updateStarEffect(true);
        host->mFiles[1]->updateStarEffect(true);
        host->mFiles[2]->updateStarEffect(true);
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        host->mButtonBack->end();
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    rp::setPaneSystemMessageByPaneName(host, "TxtInfo", "FileSelectMenu", "Select");
    al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvAppear);
}
