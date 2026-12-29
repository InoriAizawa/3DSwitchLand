#include "MapObj/BlockStateRoulette.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockStateRouletteNrvRoulette.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BlockQuestionFlying.hpp"
#include "MapObj/RouletteItem.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool rp::isInSpecialWorld()
{
    s32 courseId[2];
    PlaySession* playSession = getPlaySession();
    new (courseId) CourseId(playSession->mCourseIndex);
    return ((CourseId*)courseId)->isSpecialWorld();
}

void BlockStateRoulette::init()
{
    initNerve(&sBlockStateRouletteNrvRoulette, 1);
}

BlockStateRoulette::BlockStateRoulette(al::MapObjActor* actor, const al::ActorInitInfo& info, bool isFlying)
{
    s32 itemSet;
    al::PartsModel* superStarModel;
    mAppearDir = -1;
    mActor = actor;
    mItem = cRouletteItem_KinokoSuper;
    mIsAppearForward = false;
    mShuffleSeIndex = 0;
    mShadowOffset.x = 0.0f;
    mShadowOffset.y = 0.0f;
    mShadowOffset.z = 0.0f;
    mItemModels[0] = NULL;
    mItemModels[1] = NULL;
    mItemModels[2] = NULL;
    mItemModels[3] = NULL;
    mItemModels[4] = NULL;
    bool isForward = al::tryGetArg7(&mAppearDir, info);
    if (isForward) mIsAppearForward = true;
    al::tryGetArg6(&mAppearDir, info);
    rp::initShadowByArg4AndArg5(actor, info, !isFlying ? &mShadowOffset : NULL);
    itemSet = 0;
    al::tryGetArg0(&itemSet, info);
    s32 itemSet2 = itemSet;
    if (itemSet2 != 0) {
        if (itemSet2 == 1) {
            al::initSubActorKeeper(mActor, info, "DummyModel", 3);
            goto L4E;
        }
        if (itemSet2 == 2) {
            al::initSubActorKeeper(mActor, info, "DummyModel", 5);
            goto L4E;
        }
        if (itemSet2 != 3) goto L51;
    }
    al::initSubActorKeeper(mActor, info, "DummyModel", 4);
L4E:;
    if (itemSet == 3) goto L66;
L51:;
    rp::initItemSuperStar(actor, info);
    superStarModel = al::createPartsModelByFixFile(mActor, info, "\203\137\203\176\201\133\203\202\203\146\203\213[\203\130\201\133\203\160\201\133\203\130\203\136\201\133]" /* ダミーモデル[スーパースター] */, "SuperStar", "DummyModel", NULL);
    al::registerSubActorSyncClipping(mActor, superStarModel);
    al::hideModel(superStarModel);
    mItemModels[0] = superStarModel;
    al::setScaleAll(superStarModel, 0.7f);
L66:;
    rp::initItemKinokoSuper(actor, info);
    al::PartsModel* kinokoSuperModel = al::createPartsModelByFixFile(mActor, info, "\203\137\203\176\201\133\203\202\203\146\203\213[\203\130\201\133\203\160\201\133\203\114\203\155\203\122]" /* ダミーモデル[スーパーキノコ] */, "KinokoSuper", "DummyModel", NULL);
    al::registerSubActorSyncClipping(mActor, kinokoSuperModel);
    al::hideModel(kinokoSuperModel);
    mItemModels[1] = kinokoSuperModel;
    al::setScaleAll(kinokoSuperModel, 0.7f);
    bool v31 = rp::isInSpecialWorld();
    rp::initItemSuperLeaf(actor, info);
    al::PartsModel* superLeafModel = al::createPartsModelByFixFile(mActor, info, "\203\137\203\176\201\133\203\202\203\146\203\213[\203\130\201\133\203\160\201\133\202\261\202\314\202\315]" /* ダミーモデル[スーパーこのは] */, v31 ? "SuperLeafSpecial" : "SuperLeaf", "DummyModel", NULL);
    al::registerSubActorSyncClipping(mActor, superLeafModel);
    al::hideModel(superLeafModel);
    mItemModels[2] = superLeafModel;
    al::setScaleAll(superLeafModel, 0.7f);
    if (itemSet != 1) {
        rp::initItemFireFlower(actor, info);
        al::PartsModel* fireFlowerModel = al::createPartsModelByFixFile(mActor, info, "\203\137\203\176\201\133\203\202\203\146\203\213[\203\164\203\100\203\103\203\101\203\164\203\211\203\217\201\133]" /* ダミーモデル[ファイアフラワー] */, "FireFlower", "DummyModel", NULL);
        al::registerSubActorSyncClipping(mActor, fireFlowerModel);
        al::hideModel(fireFlowerModel);
        mItemModels[3] = fireFlowerModel;
        al::setScaleAll(fireFlowerModel, 0.7f);
        s32 itemSet3 = itemSet;
        if (itemSet3 == 2 || itemSet3 == 3) {
            rp::initItemBoomerangFlower(actor, info);
            al::PartsModel* boomerangFlowerModel = al::createPartsModelByFixFile(mActor, info, "\203\137\203\176\201\133\203\202\203\146\203\213[\203\165\201\133\203\201\203\211\203\223\203\164\203\211\203\217\201\133]" /* ダミーモデル[ブーメランフラワー] */, "BoomerangFlower", "DummyModel", NULL);
            al::registerSubActorSyncClipping(mActor, boomerangFlowerModel);
            al::hideModel(boomerangFlowerModel);
            mItemModels[4] = boomerangFlowerModel;
            al::setScaleAll(boomerangFlowerModel, 0.7f);
        }
    }
    s32 item = mItem;
    s32 i = 0;
    for (;;) {
        item = modi(item + 6, 5);
        if (!mItemModels[item]) {
            i++;
            if (i < 5) continue;
            break;
        }
    LD4:;
        al::showModel(mItemModels[item]);
        return;
    }
    item = 0;
    goto LD4;
}

al::PartsModel* al::createPartsModelByFixFile(al::LiveActor* actor, const al::ActorInitInfo& info, const char* name, const char* archiveName, const char* a5, const char* a6)
{
    al::PartsModel* p2;
    p2 = new al::PartsModel(name);
    (p2)->initPartsModelByFixFile(actor, info, archiveName, a5, a6);
    sead::FormatFixedSafeString<128> string("[PartsModel] %s", field<s32>(p2, 0x10));
    string.assureTermination();
    return p2;
}
