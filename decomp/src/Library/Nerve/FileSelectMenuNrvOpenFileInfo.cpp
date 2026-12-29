#include "Library/Nerve/FileSelectMenuNrvOpenFileInfo.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvFileInfo.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

void FileSelectMenuNrvOpenFileInfo::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateButtonGroup(host->mFileButtons);
    rp::updateButtonGroup(host->mInfoButtons);
    if (al::isFirstStep(host)) {
        FileInfo* fileInfo = host->mFileInfo;
        fileInfo->appear();
    }
    al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvFileInfo);
}
