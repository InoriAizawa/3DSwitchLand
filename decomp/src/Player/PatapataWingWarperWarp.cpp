#include "Player/PatapataWingWarperWarp.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/ActiveCamera.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraSwitcherEnd.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PuppetFunction.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Types.hpp"

void al::endCurrentObjectCamera()
{
    s32 ticketKind = al::getCameraTicketKind(al::getCurrentCameraTicket());
    if (ticketKind == 0 || ticketKind == 1) return;
    al::CameraTicket* cameraTicket = al::getCurrentCameraTicket();
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    cameraDirector->mSwitcher->end(cameraTicket);
}

void PatapataWingWarperNrvWarp::execute(al::NerveKeeper* a1)
{
    PatapataWingWarper* host = (PatapataWingWarper*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mScreenFade->end();
        rp::setPuppetTrans(host->mPuppet, host->mTrans);
        rp::setPuppetRotate(host->mPuppet, host->mRotate);
        al::endCurrentObjectCamera();
    }
    if (!al::isStep((al::IUseNerve*)host, 0x1E)) return;
    al::requestCameraReset();
    al::setNerve((al::LiveActor*)host, &sPatapataWingWarperNrvEnd);
}
