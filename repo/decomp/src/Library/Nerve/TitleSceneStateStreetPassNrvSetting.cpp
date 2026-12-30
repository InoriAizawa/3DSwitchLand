#include "Library/Nerve/TitleSceneStateStreetPassNrvSetting.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvCheckAvailable.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvDisable.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void TitleSceneStateStreetPassNrvSetting::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    WindowConfirm* windowSetting = host->mWindowSetting;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mPrevWindow = (WindowConfirmSingle*)windowSetting;
        windowSetting->appear();
    }
    if (!windowSetting->mIsAlive) {
        if (windowSetting->isDecided()) {
            al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvCheckAvailable);
            return;
        }
        if (windowSetting->isCanceled()) al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvDisable);
    }
}
