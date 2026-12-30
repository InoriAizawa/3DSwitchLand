#include "Library/Nerve/KinopioHouseSceneNrvPlayerDemo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterHolder.hpp"
#include "Library/Audio/BgmDirectorPause.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/KinopioHouseSceneParts.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Types.hpp"

extern u8 data_003B1A7C[];
extern u8 data_003B1AB0[];

void KinopioHouseSceneNrvPlayerDemo::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::pauseBeatStageBgm();
    al::updateKitList(host->mLiveActorKit, (const char*)data_003B1AB0);
    al::updateKitList(host->mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
    al::updateKitList(host->mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
    al::updateKitList(host->mLiveActorKit, (const char*)data_003B1A7C);
    al::updateKitList(host->mLiveActorKit, "\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */);
    al::updateKitList(host->mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\203\166\203\214\203\103\203\204\201\133\201\152" /* エフェクト（プレイヤー） */);
    host->mLayoutKit->update();
    rp::getCommonLayoutHolder()->updateAreas();
    rp::getCounterHolder()->update();
    al::updateKitList(host->mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
    if (rp::isPlayerBlinkFigure()) return;
    al::resumeBeatStageBgm();
    al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvWait);
}
