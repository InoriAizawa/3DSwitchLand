#include "Library/Nerve/TitleSceneNrvStreetPassConfig.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvTitleMenu.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvCloseBackground.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Scene/TitleScene.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void TitleScene::exeStreetPass()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        if (!al::isNerve((al::LiveActor*)this, &sTitleSceneNrvStreetPassConfig)) {
            mIsRequestChange3D = true;
            mIsRequestChangePadReplay = true;
            mIsRequestActive3D = false;
        }
        TitleSceneStateStreetPass* stateStreetPass = mStateStreetPass;
        stateStreetPass->appear();
    }
    if (!mIsDemoEnd) al::holdSeVolume("\203\136\203\103\203\147\203\213\203\146\203\202" /* タイトルデモ */, 0, 0, 1);
    TitleSceneStateStreetPass* stateStreetPass2 = mStateStreetPass;
    stateStreetPass2->update();
    if (al::isNerve((al::LiveActor*)this, &sTitleSceneNrvStreetPassConfig) && mIsActive3D && !mStateStreetPass->isCloseBackground()) {
        mIsRequestChange3D = true;
        mIsRequestChangePadReplay = true;
        mIsRequestActive3D = false;
    }
    if (!mStateStreetPass->isEnd()) return;
    al::setNerve((al::LiveActor*)this, &sTitleSceneNrvTitleMenu);
}

bool TitleSceneStateStreetPass::isCloseBackground()
{
    return al::isNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvCloseBackground);
}

void TitleSceneNrvStreetPassConfig::execute(al::NerveKeeper* a1)
{
    ((TitleScene*)a1->mHost)->exeStreetPass();
}
