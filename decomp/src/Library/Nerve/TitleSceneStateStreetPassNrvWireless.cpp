#include "Library/Nerve/TitleSceneStateStreetPassNrvWireless.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvEnd.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvSuccess.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

// Shows that StreetPass is on; after it the window about the wireless switch follows, where this also runs.
void TitleSceneStateStreetPass::exeSuccess()
{
    TitleSceneStateStreetPassNrvEnd* titleSceneStateStreetPassNrvEnd;
    WindowConfirmSingle* windowWireless;
    if (!al::isNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvSuccess)) {
        if (!al::isNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvWireless)) return;
        titleSceneStateStreetPassNrvEnd = &sTitleSceneStateStreetPassNrvEnd;
        windowWireless = mWindowWireless;
        if (al::isFirstStep((al::IUseNerve*)this)) windowWireless->appear();
        if (windowWireless->mIsAlive) return;
    } else {
        if (al::isFirstStep((al::IUseNerve*)this)) mIsStreetPassAllowed = true;
        titleSceneStateStreetPassNrvEnd = (TitleSceneStateStreetPassNrvEnd*)&sTitleSceneStateStreetPassNrvWireless;
        windowWireless = mWindowSuccess;
        if (al::isFirstStep((al::IUseNerve*)this)) windowWireless->appear();
        if (windowWireless->mIsAlive) return;
    }
    mPrevWindow = windowWireless;
    al::setNerve((al::LiveActor*)this, titleSceneStateStreetPassNrvEnd);
    return;
}

void TitleSceneStateStreetPassNrvWireless::execute(al::NerveKeeper* a1)
{
    ((TitleSceneStateStreetPass*)a1->mHost)->exeSuccess();
}
