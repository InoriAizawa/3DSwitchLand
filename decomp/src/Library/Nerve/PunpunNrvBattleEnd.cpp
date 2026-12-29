#include "Library/Nerve/PunpunNrvBattleEnd.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerangKill.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sound/BgmStartByName.hpp"

void PunpunNrvBattleEnd::execute(al::NerveKeeper* a1)
{
    Punpun* host = (Punpun*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::killBoomerangs(host->mBoomerangs);
        if (!host->mIsGenerated) rp::stopBgm(5);
    }
    if (!al::updateNerveState(host)) return;
    al::CameraTicket* defaultCamera = host->mDefaultCamera;
    if (defaultCamera) al::endCamera(defaultCamera);
    if (!host->mIsGenerated) rp::startBgm("AfterBattle");
    host->kill();
}
