#include "Library/Nerve/PhotoAlbumMenuNrvSelect.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/PhotoAlbumMenu.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvBack.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvSave.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Types.hpp"

void PhotoAlbumMenuNrvSelect::execute(al::NerveKeeper* a1)
{
    PhotoAlbumMenu* host = (PhotoAlbumMenu*)a1->mHost;
    al::isFirstStep(host);
    rp::updateButtonGroup(host->mButtonGroup);
    bool isTriggerB = al::isPadTriggerB(0);
    ButtonGroup* buttonGroup = host->mButtonGroup;
    if (isTriggerB) {
        rp::decideButton(buttonGroup, 3);
        return;
    }
    if (rp::isButtonReleased(buttonGroup, 3)) {
        al::setNerve((al::LiveActor*)host, &sPhotoAlbumMenuNrvBack);
        return;
    }
    bool isSave = rp::isButtonReleased(host->mButtonGroup, 2);
    ButtonGroup* buttonGroup2 = host->mButtonGroup;
    if (isSave) {
        rp::disableButton(buttonGroup2, 2);
        al::setNerve((al::LiveActor*)host, &sPhotoAlbumMenuNrvSave);
        return;
    }
    bool isPrev = rp::isButtonReleased(buttonGroup2, 0);
    ButtonGroup* buttonGroup3 = host->mButtonGroup;
    if (!isPrev) {
        if (!rp::isButtonBusy(buttonGroup3, 0) && (al::isPadTriggerLeftStickLeft(0) || al::isPadTriggerLeft(0))) rp::decideButton(host->mButtonGroup, 0);
    } else {
        rp::enableButton(buttonGroup3, 0);
        s32 prevIndex = host->mSelectIndex - 1;
        host->mSelectIndex = prevIndex;
        if (prevIndex < 0) host->mSelectIndex = host->mPhotoNum - 1;
        host->updatePage();
    }
    bool isNext = rp::isButtonReleased(host->mButtonGroup, 1);
    ButtonGroup* buttonGroup4 = host->mButtonGroup;
    if (!isNext) {
        if (rp::isButtonBusy(buttonGroup4, 1) || (!al::isPadTriggerLeftStickRight(0) && !al::isPadTriggerRight(0))) return;
        rp::decideButton(host->mButtonGroup, 1);
        return;
    }
    rp::enableButton(buttonGroup4, 1);
    s32 nextIndex = host->mSelectIndex + 1;
    s32 photoNum = host->mPhotoNum;
    host->mSelectIndex = nextIndex;
    if (nextIndex >= photoNum) host->mSelectIndex = 0;
    host->updatePage();
}

bool rp::isButtonBusy(ButtonGroup* buttonGroup, s32 index)
{
    ButtonBase* buttonBase = rp::getButton(buttonGroup, index);
    if (((ButtonBase_14&)*buttonBase).isDisabled()) return false;
    ButtonBase* buttonBase2 = rp::getButton(buttonGroup, index);
    return ((ButtonBase_14&)*buttonBase2).isDeciding();
}
