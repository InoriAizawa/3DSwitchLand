#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterHolder.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvGameOver.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Save/GameDataFileCoin.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/StageScene.hpp"

void StageScene::exeMissEnd()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        WipeRing* wipeRing = mWipeRing;
        wipeRing->appear();
    }
    al::holdSeVolumeSystem("\203\176\203\130" /* ミス */, 2, 0);
    updatePlayer(false);
    al::getLiveActorKit()->mFogDirector->mIsStopUpdate = true;
    al::getLiveActorKit()->mClippingDirector->mViewGroupHolder->unk10 = 1;
    if (!al::isGreaterStep((al::IUseNerve*)this, 0x23)) return;
    rp::tryKill(mTimeUpText);
    rp::tryKill(mMissText);
    rp::getCommonLayoutHolder()->killLayouts();
    rp::getCounterHolder()->killCounterCoin();
    CounterTimeLimit* counterTimeLimit = mCounterTimeLimit;
    if (counterTimeLimit) counterTimeLimit->kill();
    rp::addCourseMissCount();
    MysteryBoxRuleObj* mysteryBoxRuleObj = mMysteryBoxRuleObj;
    if (mysteryBoxRuleObj) mysteryBoxRuleObj->kill();
    if (rp::getCurrentPlayerLeftNum() <= 0) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvGameOver);
        return;
    }
    rp::subPlayerLeftNum();
    kill();
}
