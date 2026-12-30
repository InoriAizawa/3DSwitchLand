#include "Library/Nerve/FileSelectMenuNrvWaitDecidedButton.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void FileSelectMenuNrvWaitDecidedButton::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateButtonGroup(host->mFileButtons);
    rp::updateButtonGroup(host->mInfoButtons);
    ButtonBase* decidedButton = host->mDecidedButton;
    if (((ButtonBase_14&)*decidedButton).isReleased()) {
        ButtonBase* decidedButton2 = host->mDecidedButton;
        decidedButton2->release();
        al::setNerve((al::LiveActor*)host, host->mNextNerve);
        host->mDecidedButton = NULL;
        host->mNextNerve = NULL;
    }
}
