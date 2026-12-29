#include "MapObj/MysteryBoxRuleObj.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorPatapataWing.hpp"
#include "Layout/CounterMii.hpp"
#include "Layout/CounterTimeLimitKill.hpp"
#include "Layout/CounterTimeLimitMini.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/MysteryBoxRuleObjNrvCountDown.hpp"
#include "Library/Nerve/MysteryBoxRuleObjNrvIntroduce.hpp"
#include "Library/Nerve/MysteryBoxRuleObjNrvStartPuppet.hpp"
#include "Library/Nerve/MysteryBoxRuleObjNrvStreetPassExplain.hpp"
#include "Library/Nerve/MysteryBoxRuleObjNrvTimeUp.hpp"
#include "Library/Nerve/MysteryBoxRuleObjNrvWaitPlayer.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/MysteryBoxReceived.hpp"
#include "Save/MysteryBoxSend.hpp"
#include "Save/PlaySessionBonus.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sound/BgmStartByName.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

extern const char* data_003F165C;

void rp::stopPuppetAnim(PlayerPuppet* puppet)
{
    puppet->stopAnim();
}

void MysteryBoxRuleObj::init(const al::ActorInitInfo& info)
{
    al::initExecutorMapObjMovement(this, info);
    rp::useMessageWindow();
    rp::killCounterTimeLimit();
    CounterTimeLimitMini* timer2 = new CounterTimeLimitMini(info.mLayoutInitInfo);
    mTimer = timer2;
    rp::setTimerNumber((al::LayoutActor*)timer2, 0xA);
    CounterTimeLimitMini* timer = mTimer;
    timer->appear();
    if (rp::isMysteryBoxReceived()) {
        MysteryBoxData* mysteryBoxData = rp::getMysteryBoxData();
        CounterMii* counterMii_ = new CounterMii(info.mLayoutInitInfo, mysteryBoxData, mysteryBoxData->mStarNum, mysteryBoxData->mIsAssistBlockUnused);
        mStreetPassLayout = counterMii_;
        vcall<void>(counterMii_, 0x4);
    }
    MysteryBoxStreetPass* streetPass = new MysteryBoxStreetPass();
    mStreetPass = streetPass;
    rp::sendMysteryBox(streetPass);
    al::invalidateClipping(this);
    al::initActorSeKeeper(this, sead::SafeString("MysteryBoxRuleObj"), 4);
    rp::invalidateItemStockPatapataWing();
    if ((isGameDataFlagOn(data_003F165C) ^ 1) == 0) {
        al::initNerve(this, &sMysteryBoxRuleObjNrvWaitPlayer, 0);
    } else {
        al::initNerve(this, &sMysteryBoxRuleObjNrvIntroduce, 0);
    }
    makeActorAppeared();
}

void MysteryBoxRuleObj::kill()
{
    CounterTimeLimitMini* timer = mTimer;
    timer->kill();
    CounterMii* streetPassLayout = mStreetPassLayout;
    if (streetPassLayout) streetPassLayout->kill();
    al::LiveActor::kill();
}

MysteryBoxRuleObj::MysteryBoxRuleObj(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mTimer = NULL;
    mStreetPassLayout = NULL;
    mStreetPass = NULL;
    mPuppet = NULL;
}

bool MysteryBoxRuleObj::isCaught()
{
    return al::isDead(this);
}

bool al::isDead(al::LiveActor* actor)
{
    return actor->mFlags.mIsDead;
}

void MysteryBoxRuleObjNrvTimeUp::execute(al::NerveKeeper* a1)
{
    MysteryBoxRuleObj* host = (MysteryBoxRuleObj*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::setTimerNumber(host->mTimer, 0);
        rp::stopBgm(0xA);
    }
    if (!al::isStep(host, 0xF)) return;
    if ((isGameDataFlagOn(data_003F165C) ^ 1) == 0) {
        host->kill();
        return;
    }
    al::setNerve(host, &sMysteryBoxRuleObjNrvStartPuppet);
}

void MysteryBoxRuleObjNrvWaitPlayer::execute(al::NerveKeeper* a1)
{
    MysteryBoxRuleObj* host = (MysteryBoxRuleObj*)a1->mHost;
    if (!rp::isPlayerOnGround()) return;
    rp::startBgm("Stage");
    al::setNerve(host, &sMysteryBoxRuleObjNrvCountDown);
}

void MysteryBoxRuleObjNrvCountDown::execute(al::NerveKeeper* a1)
{
    MysteryBoxRuleObj* host = (MysteryBoxRuleObj*)a1->mHost;
    s32 restStep = 0x149 - al::getNerveStep(host);
    s32 scaledRestStep = (s32)((join(0, restStep) + (s64)(s32)(s32)0x88888889 * restStep) >> 32);
    rp::setTimerNumber(host->mTimer, (scaledRestStep >> 4) - (scaledRestStep >> 0x1F));
    if (al::isStep(host, 0x10E) || al::isStep(host, 0xF0) || al::isStep(host, 0xD2)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyMysteryBTimerCountDown");
    if (al::isStep(host, 0x12C)) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyMysteryBTimerCountUp");
        al::setNerve(host, &sMysteryBoxRuleObjNrvTimeUp);
    }
}

void MysteryBoxRuleObjNrvStreetPassExplain::execute(al::NerveKeeper* a1)
{
    MysteryBoxRuleObj* host = (MysteryBoxRuleObj*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::changeBgmVolume(2, 0x14);
        rp::startBgm("Intro");
        rp::startMessageWindow("MysteryBox", "MysteryBox_StreetPassExplain", false);
        rp::invalidateGuideView3D();
    }
    if (rp::isMessageWindowAlive()) return;
    rp::changeBgmVolume(0, 0x14);
    rp::stopBgm(0xA);
    rp::onGameDataFlag(data_003F165C);
    rp::endPuppet(&host->mPuppet);
    rp::validateGuideView3D();
    host->kill();
}

void MysteryBoxRuleObjNrvIntroduce::execute(al::NerveKeeper* a1)
{
    MysteryBoxRuleObj* host = (MysteryBoxRuleObj*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::changeBgmVolume(2, 0x14);
        rp::startBgm("Intro");
        rp::startMessageWindow("MysteryBox", "MysteryBox_Introduce", true);
        rp::invalidateGuideView3D();
    }
    if (rp::isMessageWindowAlive()) return;
    rp::changeBgmVolume(0, 0x14);
    rp::stopBgm(0xA);
    rp::validateGuideView3D();
    al::setNerve(host, &sMysteryBoxRuleObjNrvWaitPlayer);
}

void MysteryBoxRuleObjNrvStartPuppet::execute(al::NerveKeeper* a1)
{
    MysteryBoxRuleObj* host = (MysteryBoxRuleObj*)a1->mHost;
    if (!rp::tryStartPuppet(&host->mPuppet)) return;
    rp::stopPuppetAnim(host->mPuppet);
    al::setNerve(host, &sMysteryBoxRuleObjNrvStreetPassExplain);
}
