#include "Library/Nerve/FileSelectMenuNrvDeleteFile.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvMessageWindow.hpp"
#include "Library/Nerve/FileSelectMenuNrvRenewFile.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/SaveDataAccess.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

void FileSelectMenuNrvDeleteFile::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateSaveDataAccess();
    if (al::isFirstStep(host)) {
        host->setActive(false, false);
        host->mFiles[0]->updateStarEffect(true);
        host->mFiles[1]->updateStarEffect(true);
        host->mFiles[2]->updateStarEffect(true);
        al::startPaneGroupAnim(host, sFileButtonPaneNames[host->mFileIndex], "DeleteFile", 0);
        host->mButtonBack->end();
    }
    if (!al::isPaneGroupAnimEnd(host, sFileButtonPaneNames[host->mFileIndex], 0)) return;
    if (host->unk2D != 2) {
        al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvRenewFile);
        return;
    }
    host->mNextResultWindow = host->mResultWindows[2];
    host->mNextNerve = &sFileSelectMenuNrvRenewFile;
    al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvMessageWindow);
}
