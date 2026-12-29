#include "Library/Nerve/FileSelectMenuNrvDecideFile.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvDecideFile::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateButtonGroup(host->mFileButtons);
    rp::updateButtonGroup(host->mInfoButtons);
    if (al::isFirstStep(host)) {
        host->setActive(false, false);
        host->mFiles[0]->updateStarEffect(true);
        host->mFiles[1]->updateStarEffect(true);
        host->mFiles[2]->updateStarEffect(true);
        host->mButtonBack->end();
    }
    if (!rp::isButtonReleased(host->mFileButtons, host->mFileIndex) && !al::isGreaterEqualStep(host, 8)) return;
    rp::resetButtonGroup(host->mFileButtons);
    rp::resetButtonGroup(host->mInfoButtons);
    al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvEnd);
}
