#include "Sequence/ProductStateTitleNrvDestroy.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Resource/ResourceSystem.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/TitleScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Sequence/ProductStateTitleNrvEnd.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void initGameDataDate()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    GameDataCommon* commonData = gameDataHolder->mCommonData;
    if (commonData->mIsDateInitialized) return;
    commonData->mIsDateInitialized = true;
    commonData->mDate.setNow();
}

bool rp::isNeedLoadSecondResident()
{
    bool isNeedLoad = al::isInitializedMiiSystem();
    if (isNeedLoad) {
        isNeedLoad = al::isEmptyResourceCategory((const char*)data_003EF534);
        if (isNeedLoad) isNeedLoad = true;
    }
    return isNeedLoad;
}

void ProductStateTitleNrvDestroy::execute(al::NerveKeeper* a1)
{
    ProductStateTitle* host = (ProductStateTitle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    TitleScene* titleScene = host->mTitleScene;
    if (titleScene) delete titleScene;
    host->mTitleScene = NULL;
    rp::freeSceneHeap(true);
    rp::setInTitle(false);
    initGameDataDate();
    if (!rp::isNeedLoadSecondResident()) {
        host->kill();
        return;
    }
    al::setNerve((al::LiveActor*)host, &sProductStateTitleNrvEnd);
}
