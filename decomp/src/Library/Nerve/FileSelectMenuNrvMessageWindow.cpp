#include "Library/Nerve/FileSelectMenuNrvMessageWindow.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Types.hpp"

void FileSelectMenuNrvMessageWindow::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    WindowConfirmSingle* nextResultWindow = host->mNextResultWindow;
    if (al::isFirstStep(host)) {
        host->setActive(false, false);
        host->mFiles[0]->updateStarEffect(false);
        host->mFiles[1]->updateStarEffect(false);
        host->mFiles[2]->updateStarEffect(false);
        nextResultWindow->appear();
    }
    if (rp::updateSaveDataAccess() && nextResultWindow->isEnd() && !nextResultWindow->mIsAlive) {
        al::setNerve((al::LiveActor*)host, host->mNextNerve);
        host->mNextResultWindow = NULL;
        host->mNextNerve = NULL;
    }
}
