#include "Library/Nerve/KinopioHouseSceneNrvPuppet.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/KinopioHouseSceneParts.hpp"

void KinopioHouseSceneNrvPuppet::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::changeBgmVolume(2, 0x14);
        rp::invalidateStageOperation();
    }
    host->updatePlay();
    if (host->mPlayerHolder->mIsPuppetActive) return;
    rp::validateSceneInput();
    rp::changeBgmVolume(0, 0x14);
    al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvWait);
}
