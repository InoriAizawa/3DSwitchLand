#include "Item/ItemAppear.hpp"
#include "Layout/ButtonDecide.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonDecideNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sound/SeActionTryStart.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/Application.hpp"

void ButtonDecide::onSelect(bool isKeepAnim, bool isSe)
{
    if (!isKeepAnim) {
        ButtonPaneAnim* anim = mAnim;
        anim->start(mWaitAnimName, 0);
    }
    if (isSe) al::tryStartSeByAction(&((al::IUseAudioKeeper&)*this), "ButtonOn");
}

void ButtonDecide::onUnselect()
{
    al::setNerve((al::LiveActor*)this, &sButtonDecideNrvWait);
}

bool ButtonDecide::isSelectable()
{
    return isDisabled() ^ 1;
}
