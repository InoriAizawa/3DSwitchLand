#include "Camera/SceneCameraUtil.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvStart.hpp"
#include "Player/GhostPlayerStop.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Sequence/PlaySessionPowerUp.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void PatapataWingWarper::start(PlayerPuppet* puppet)
{
    rp::stopGhostPlayer(0);
    mPuppet = puppet;
    rp::invalidateStageElapsedTime();
    al::pauseAllBgm();
    al::setSoundEnvironment("\203\160\203\136\203\160\203\136\202\314\211\110" /* パタパタの羽 */, 0xA);
    al::setNerve((al::LiveActor*)this, &sPatapataWingWarperNrvStart);
}
