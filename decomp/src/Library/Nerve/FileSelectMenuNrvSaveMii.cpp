#include "Library/Nerve/FileSelectMenuNrvSaveMii.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvDecideCreatedFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvFileInfo.hpp"
#include "Library/Nerve/FileSelectMenuNrvMessageWindow.hpp"
#include "Library/Nerve/FileSelectMenuNrvSaveNewFile.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Save/SaveDataAccessSequenceLayout.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

void FileSelectMenuNrvSaveMii::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateButtonGroup(host->mFileButtons);
    rp::updateButtonGroup(host->mInfoButtons);
    if (al::isFirstStep(host)) {
        host->setActive(false, false);
        host->mFiles[0]->updateStarEffect(false);
        host->mFiles[1]->updateStarEffect(false);
        host->mFiles[2]->updateStarEffect(false);
    }
    if (!rp::updateSaveDataAccess() || isAliveSaveDataAccessLayout()) return;
    if (!al::isNerve((al::LiveActor*)host, &sFileSelectMenuNrvSaveNewFile)) {
        al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvFileInfo);
        return;
    }
    host->mNextResultWindow = host->mCreatedWindow;
    host->mNextNerve = &sFileSelectMenuNrvDecideCreatedFile;
    al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvMessageWindow);
}
