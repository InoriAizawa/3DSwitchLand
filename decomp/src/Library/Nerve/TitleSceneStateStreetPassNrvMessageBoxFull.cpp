#include "Library/Nerve/TitleSceneStateStreetPassNrvMessageBoxFull.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void TitleSceneStateStreetPassNrvMessageBoxFull::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    host->mIsStreetPassAllowed = false;
    WindowConfirmSingle* window = host->mWindowMessageBoxFull;
    if (al::isFirstStep((al::IUseNerve*)host)) window->appear();
    if (window->mIsAlive) return;
    host->mPrevWindow = window;
    al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvEnd);
}
