#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/Spotlight.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Math/Vector.hpp"
#include "Player/GhostPlayerRestart.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void rp::setPuppetVelocity(PlayerPuppet* puppet, const sead::Vector3f& velocity)
{
    puppet->setVelocity(velocity);
}

// Ends the jingles, then plays the music of that name or, without one, brings back what played.
void al::BgmLineDirector::endJingle(const char* bgmName)
{
    mMiniGameLine->stop(0, false);
    mMiniGameLine->mIsActive = false;
    mNoteObjLine->stop(0, false);
    mNoteObjLine->mIsActive = false;
    if (bgmName) {
        startStageLine(bgmName);
        return;
    }
    if (!findPlayingLine()) return;
    findPlayingLine()->resume(0x1E);
}

void rp::endJingle(const char* bgmName)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->endJingle(bgmName);
}

bool rp::isWipeAlive()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    return commonLayoutHolder->mWhiteFadeUpper->mIsAlive;
}

void rp::startSpotlight()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    if (!commonLayoutHolder->mSpotLight) return;
    CommonLayoutHolder* commonLayoutHolder2 = rp::getCommonLayoutHolder();
    commonLayoutHolder2->mSpotLight->startAppear();
}

void PatapataWingWarperNrvEnd::execute(al::NerveKeeper* a1)
{
    PatapataWingWarper* host = (PatapataWingWarper*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::startSpotlight();
        rp::openWipe(-1.0f);
        rp::startPuppetAction(host->mPuppet, "PatapataWingEnd");
        rp::endJingle(host->mBgmName);
        al::setSoundEnvironment("\222\312\217\355" /* 通常 */, 0xA);
    }
    if (rp::isWipeAlive() || !host->mPuppet->isActionEnd()) return;
    rp::setPuppetVelocity(host->mPuppet, sead::Vector3f::zero);
    host->mPuppet = NULL;
    al::setNerve((al::LiveActor*)host, &sPatapataWingWarperNrvWait);
    rp::restartGhostPlayer(0xF);
}
