#include "MapObj/WarpPorter.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorPatapataWing.hpp"
#include "Item/ItemStockPatapataWing.hpp"
#include "Layout/CounterTimeLimitMini.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/WipeClose.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmMiniGameStop.hpp"
#include "Library/Audio/BgmSituationStart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WarpPorterNrvArrive.hpp"
#include "Library/Nerve/WarpPorterNrvCountDown.hpp"
#include "Library/Nerve/WarpPorterNrvIn.hpp"
#include "Library/Nerve/WarpPorterNrvOut.hpp"
#include "Library/Nerve/WarpPorterNrvReturn.hpp"
#include "Library/Nerve/WarpPorterNrvWait.hpp"
#include "Library/Nerve/WarpPorterNrvWarp.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Save/MysteryBoxSend.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool WarpPorter::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v;
    if (!rp::isMsgBindStart(msg)) {
        v = rp::isMsgBindInit(msg);
        if (!v) return v;
        rp::stopTimeLimit();
        mPlayerPuppet = rp::startPlayerPuppet(self, other);
        rp::invalidateStageOperation();
        rp::invalidateItemStockPatapataWing();
        if (!al::isNerve(this, &sWarpPorterNrvWait)) {
            al::setNerve(this, &sWarpPorterNrvReturn);
        } else {
            al::onDrawClipping(this);
            al::setNerve(this, &sWarpPorterNrvIn);
        }
    }
    v = true;
    return v;
}

void WarpPorter::init(const al::ActorInitInfo& info)
{
    mIsKinopioHouse = al::isObjectName(info, "WarpPorterKinopioHouse");
    al::initActorWithArchiveName(this, info, "WarpPorter", NULL);
    al::initNerve(this, &sWarpPorterNrvWait, 0);
    al::getLinksTransAndQuat(&mWarpTrans, &mWarpQuat, info, 0);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    mBindPos.z = vector3f->z;
    mBindPos.x = x13;
    mBindPos.y = y;
    al::setHitSensorPosPtr(this, "Bind", &mBindPos);
    al::tryGetArg0(&mTimer, info);
    if (mTimer <= 0) mTimer = 0x12C;
    CounterTimeLimitMini* p = new CounterTimeLimitMini(info.mLayoutInitInfo);
    mTimerLayout = p;
    vcall<void>(p, 0x8);
    makeActorAppeared();
}

WarpPorter::WarpPorter(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    f32 y;
    f32 z;
    mPlayerPuppet = NULL;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mWarpQuat.x = sead::Quatf::unit.x;
    mWarpQuat.y = x5;
    mWarpQuat.z = x6;
    mWarpQuat.w = x7;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mWarpTrans.x = sead::Vector3f::zero.x;
    mWarpTrans.y = y;
    mWarpTrans.z = z;
    mTimer = 0x12C;
    f32 x8 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mBindPos.z = sead::Vector3f::zero.z;
    mBindPos.x = x8;
    mBindPos.y = y2;
    mIsKinopioHouse = false;
    mTimerLayout = NULL;
}

void al::startMiniGameBgmTrack(s32 step)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->startMiniGameTrack(step);
}

void al::BgmLineDirector::startMiniGameTrack(s32 step)
{
    mMiniGameLine->resume(step);
}

void WarpPorterNrvWait::execute(al::NerveKeeper* a1)
{
    WarpPorter* host = (WarpPorter*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void WarpPorterNrvArrive::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    WarpPorter* host = (WarpPorter*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::validateSceneInput();
        al::invalidateHitSensors(host);
        al::requestCameraReset();
        vector.x = 0.0f;
        vector.y = -45.0f;
        vector.z = 0.0f;
        rp::setPuppetVelocity(host->mPlayerPuppet, vector);
        al::startSeVolume("\222\312\217\355" /* 通常 */, 0);
    }
    rp::movePuppetInAir(host->mPlayerPuppet);
    if (!rp::isPuppetOnGround(host->mPlayerPuppet)) return;
    s32 v15 = host->mTimer + 0x1D;
    s32 v16 = (s32)((join(0, v15) + (s64)(s32)(s32)0x88888889 * v15) >> 32);
    rp::setTimerNumber(host->mTimerLayout, (v16 >> 4) - (v16 >> 0x1F));
    CounterTimeLimitMini* timerLayout = host->mTimerLayout;
    timerLayout->appear();
    rp::endPuppetAndNull(&host->mPlayerPuppet, NULL);
    al::setNerve(host, &sWarpPorterNrvCountDown);
    al::startMiniGameBgmTrack(0);
}

void WarpPorterNrvCountDown::execute(al::NerveKeeper* a1)
{
    WarpPorter* host = (WarpPorter*)a1->mHost;
    s32 v = host->mTimer + 0x1D;
    s32 v2 = (s32)((join(0, v) + (s64)(s32)(s32)0x88888889 * v) >> 32);
    rp::setTimerNumber(host->mTimerLayout, (v2 >> 4) - (v2 >> 0x1F));
    s32 timer = host->mTimer;
    if (timer > 0) {
        timer--;
        host->mTimer = timer;
    }
    if (timer == 0x5A || timer == 0x3C || timer == 0x1E) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyMysteryBTimerCountDown");
    if (host->mTimer == 1) al::validateHitSensors(host);
    if (host->mTimer == 0) {
        rp::closeWipe(1.0f);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyMysteryBTimerCountUp");
        al::tryOffStageSwitchA(&((al::IUseStageSwitch&)*host));
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        f32 x21 = vector3f->x;
        f32 y = vector3f->y;
        host->mBindPos.z = vector3f->z;
        host->mBindPos.x = x21;
        host->mBindPos.y = y;
    }
}

void WarpPorterNrvOut::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    WarpPorter* host = (WarpPorter*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Out");
        al::stopMiniGameBgm(0x14);
        al::startSeVolume("\203\217\201\133\203\166\203\174\201\133\203\136\201\133\203\217\203\103\203\166" /* ワープポーターワイプ */, 0);
        al::requestCameraReset();
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("Jump"));
        vector.x = 0.0f;
        vector.y = 50.0f;
        vector.z = 0.0f;
        rp::setPuppetVelocity(host->mPlayerPuppet, vector);
        rp::endPuppetAndNull(&host->mPlayerPuppet, &sWarpPorterBindEndParam);
        rp::validateSceneInput();
        rp::validateItemStockPatapataWing();
        al::invalidateHitSensors(host);
        al::invalidateDrawClipping(host);
        rp::restartTimeLimit();
    }
    if (!al::isActionEnd(host)) return;
    al::startSeVolume("\222\312\217\355" /* 通常 */, 0xA);
    host->kill();
}

void WarpPorterNrvWarp::execute(al::NerveKeeper* a1)
{
    WarpPorter* host = (WarpPorter*)a1->mHost;
    al::isFirstStep(host);
    if (!rp::isWipeClosed()) return;
    rp::showPuppetModel(host->mPlayerPuppet);
    rp::setPuppetTrans(host->mPlayerPuppet, host->mWarpTrans);
    rp::setPuppetQuat(host->mPlayerPuppet, host->mWarpQuat);
    rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("Fall"));
    rp::setPuppetVelocity(host->mPlayerPuppet, sead::Vector3f::zero);
    rp::openWipe(-1.0f);
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sWarpPorterNrvArrive);
}

void WarpPorterNrvReturn::execute(al::NerveKeeper* a1)
{
    WarpPorter* host = (WarpPorter*)a1->mHost;
    if (al::isFirstStep(host)) {
        CounterTimeLimitMini* timerLayout = host->mTimerLayout;
        timerLayout->kill();
        sead::Vector3f* vector3f = &al::getTrans(host);
        rp::setPuppetTrans(host->mPlayerPuppet, *vector3f);
        sead::Quatf* quatf = &al::getQuat(host);
        rp::setPuppetQuat(host->mPlayerPuppet, *quatf);
        rp::openWipe(-1.0f);
    }
    al::setNerve(host, &sWarpPorterNrvOut);
}

void WarpPorterNrvIn::execute(al::NerveKeeper* a1)
{
    WarpPorter* host = (WarpPorter*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "In");
        rp::startPuppetSe(host->mPlayerPuppet, "SePvWarpStart");
        al::startSituationBgm("Porter", -1);
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("Wait"));
        rp::hidePuppetModel(host->mPlayerPuppet);
        al::startSeVolume("\203\217\201\133\203\166\203\174\201\133\203\136\201\133\203\217\203\103\203\166" /* ワープポーターワイプ */, 0xA);
    }
    if (!al::isActionEnd(host)) return;
    rp::closeWipe(1.0f);
    al::setNerve(host, &sWarpPorterNrvWarp);
}
