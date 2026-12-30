#include "Boss/BunbunParts.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunDamageTrack.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateBattleBase.hpp"
#include "Boss/BunbunStateBattleVs2.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/GororiParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Audio/BgmMiniGameStop.hpp"
#include "Library/Audio/BgmSituationStart.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunNrvAfterDie.hpp"
#include "Library/Nerve/BunbunNrvBattle1st.hpp"
#include "Library/Nerve/BunbunNrvBattle2nd.hpp"
#include "Library/Nerve/BunbunNrvDemo.hpp"
#include "Library/Nerve/BunbunNrvDemoAppear.hpp"
#include "Library/Nerve/BunbunNrvDie.hpp"
#include "Library/Nerve/BunbunNrvDiePressDown.hpp"
#include "Library/Nerve/BunbunNrvWaitPuppet.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchDeadOn.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBindableSensorCompare.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/PatapataWingWarperIsStart.hpp"
#include "Sound/BgmStartByName.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003D6664[];

bool Bunbun::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (al::isNerve(this, &sBunbunNrvBattle1st)) {
        BunbunStateBattleBase* stateBattle1st = mStateBattle1st;
        return stateBattle1st->receiveMsg(msg, other, self);
    }
    if (al::isNerve(this, &sBunbunNrvBattle2nd)) {
        BunbunStateBattleBase* stateBattle2nd = mStateBattle2nd;
        return stateBattle2nd->receiveMsg(msg, other, self);
    }
    if (!al::isMsgPlayerFireBallAttack(msg)) {
        isReceived = al::isMsgPlayerBoomerangReflect(msg);
        if (!isReceived) return isReceived;
    }
    rp::startHitReactionAttackerByMsg(msg, self, other);
    isReceived = true;
    return isReceived;
}

void Bunbun::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sBunbunNrvBattle1st)) {
        BunbunStateBattleBase* stateBattle1st = mStateBattle1st;
        stateBattle1st->attackSensor(self, other);
        return;
    }
    if (!al::isNerve(this, &sBunbunNrvBattle2nd)) {
        al::sendMsg43(other, self);
        return;
    }
    BunbunStateBattleBase* stateBattle2nd = mStateBattle2nd;
    stateBattle2nd->attackSensor(self, other);
}

void Bunbun::startBattle()
{
    al::setNerve(this, &sBunbunNrvBattle1st);
}

void Bunbun::appearForDemo()
{
    appear();
    al::setNerve(this, &sBunbunNrvDemo);
}

void Bunbun::startKouraAttackCamera()
{
    if (mIsGenerated && !mIsPartnerDead) return;
    al::endCamera(mDefaultCamera);
    al::startCamera(mShellAttackCamera);
}

// Does what endKouraAttackCamera does.
void Bunbun::endKouraAttack()
{
    endKouraAttackCamera();
}

void Bunbun::endKouraAttackCamera()
{
    if (mIsGenerated && !mIsPartnerDead) return;
    al::endCamera(mShellAttackCamera);
    al::startCamera(mDefaultCamera);
}

void Bunbun::init(const al::ActorInitInfo& info)
{
    void* battle2nd;
    BunbunDamageTrack* track;
    al::initActor(this, info);
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    void* param = operator new(8);
    if (param) {
        void* p2 = param;
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(this, "[\221\123\221\314]\216\200\214\343\202\314\212\324" /* [全体]死後の間 */);
        param = p2;
        field<s32>(p2, 0x4) = (s32)al::getActorParam(this, "[\221\123\221\314]\222\342\216\176" /* [全体]停止 */);
    }
    mParam = (BunbunParam*)param;
    al::tryGetArg7(&mIsShortDemo, info);
    mIsGenerated = rp::isGeneratedByParent(info);
    mDefaultCamera = al::initObjectCamera(this, info, "Main");
    al::CameraTicket* cameraTicket = al::initObjectCamera(this, info, "ShellAttack");
    bool isGenerated = mIsGenerated;
    mShellAttackCamera = cameraTicket;
    if (!isGenerated) {
        if (!mIsShortDemo) mDemoCamera = al::initObjectCamera(this, info, "Demo");
        al::hideModel(this);
    }
    copyMatrix(&mWallHitMtx, &sIdentityMatrix34);
    copyMatrix(&mSideWallHitMtx, &sIdentityMatrix34);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "SpinWallHit1", &mWallHitMtx);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "SpinWallHit2", &mSideWallHitMtx);
    ItemStateScaleParam* scaleParam = new ItemStateScaleParam();
    mScaleParam = scaleParam;
    field<f32>(scaleParam, 0x10) = -0.15f;
    mScaleParam->mReactionSpring = 0.9f;
    mScaleParam->mReactionDamping = 0.7f;
    mScaleState = new ItemStateScale(mScaleParam);
    rp::initItemPopCoin(this, info, 0xA);
    al::tryGetArg6(&mBgmType, info);
    al::invalidateClipping(this);
    al::initNerve(this, &sBunbunNrvWaitPuppet, 2);
    if (!al::isObjectName(info, "Bunbun")) {
        if (!al::isObjectName(info, "BunbunVs2")) goto LE1;
        void* shellTracks = operator new(0x14);
        if (shellTracks) {
            new (shellTracks) al::LiveActorGroup("\203\122\203\105\203\211\220\325\203\212\203\130\203\147" /* コウラ跡リスト */, 0x28);
            field<s32>(shellTracks, 0x0) = (s32)data_003D6664;
        }
        void* p7 = shellTracks;
        mShellTracks = (al::LiveActorGroup*)shellTracks;
        s32 i = 0;
        if (field<s32>(shellTracks, 0x8) > 0) {
            do {
                track = new BunbunDamageTrack("BunbunShellTrack");
                al::initCreateActorNoPlacementInfo((al::LiveActor*)track, info);
                vcall<void>(p7, 0x0, (s32)track);
                i++;
            } while (field<s32>(p7, 0x8) > i);
        }
        mStateBattle1st = new BunbunStateBattleVs2(this, mShellTracks, &mWallHitMtx, &mSideWallHitMtx, "1st");
        battle2nd = new BunbunStateBattleVs2(this, mShellTracks, &mWallHitMtx, &mSideWallHitMtx, "2nd");
    } else {
        mStateBattle1st = new BunbunStateBattle(this, &mWallHitMtx, &mSideWallHitMtx, "1st");
        battle2nd = new BunbunStateBattle(this, &mWallHitMtx, &mSideWallHitMtx, "2nd");
    }
    mStateBattle2nd = (BunbunStateBattleBase*)battle2nd;
    al::initNerveState(this, mStateBattle1st, &sBunbunNrvBattle1st, "\202\120\211\361\220\355" /* １回戦 */);
    al::initNerveState(this, mStateBattle2nd, &sBunbunNrvBattle2nd, "\202\121\211\361\220\355" /* ２回戦 */);
LE1:;
    al::trySyncStageSwitchAppear(this);
}

void BunbunNrvDie::execute(al::NerveKeeper* a1)
{
    ((Bunbun*)a1->mHost)->exeDie();
}

void Bunbun::exeDie()
{
    if (al::isFirstStep(this)) {
        if (al::isNerve(this, &sBunbunNrvDiePressDown)) {
            al::tryStartAction(this, "DiePressDown");
            al::faceToTarget(this, *al::getSceneCameraPos());
        }
        sead::Vector3f* vector3f = al::getVelocityPtr(this);
        vector3f->x = 0.0f;
        vector3f->y = 0.0f;
        vector3f->z = 0.0f;
        if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*this))) al::onStageSwitchB(&((al::IUseStageSwitch&)*this));
    }
    al::ActorParamMove* stopMove = mParam->mStopMove;
    rp::walkAndTurnToPlayer(this, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isActionEnd(this)) return;
    if (!mIsGenerated || mIsPartnerDead) al::endCamera(mDefaultCamera);
    rp::appearPopCoinsRandom(this, al::getTrans(this), sead::Vector3f::ey, 0xA, 0.5f, true);
    al::startHitReactionDeath(this);
    if (!mIsGenerated) {
        s32 bgmType = mBgmType;
        if (bgmType == 0) {
            rp::startBgm("AfterBattle");
        } else if (bgmType == 1) {
            al::stopMiniGameBgm(0);
        }
    }
    al::hideModel(this);
    al::invalidateHitSensors(this);
    al::setNerve(this, &sBunbunNrvAfterDie);
}

void Bunbun::control()
{
    mScaleState->update();
    al::setScale(this, mScaleState->mScale);
    if (!rp::isPatapataWingWarpStart()) return;
    rp::setPatapataWingWarpBgm("AfterBattle");
    kill();
}

Bunbun::Bunbun(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPlayerPuppet = NULL;
    mDemoCamera = NULL;
    mDefaultCamera = NULL;
    mShellAttackCamera = NULL;
    mStateBattle1st = NULL;
    mStateBattle2nd = NULL;
    mParam = NULL;
    constructArray(&mWallHitMtx, (void*)&constructMatrix34f, 0x30, 2);
    mShellTracks = NULL;
    mIsGenerated = false;
    mIsPartnerDead = false;
    mIsShortDemo = false;
    mBgmType = 0;
    mScaleState = NULL;
    mScaleParam = NULL;
}

void BunbunNrvAfterDie::execute(al::NerveKeeper* a1)
{
    Bunbun* host = (Bunbun*)a1->mHost;
    if (!al::isStep(host, *host->mParam->mAfterDieTime)) return;
    if (al::isOnSwitchDeadOn(&((al::IUseStageSwitch&)*host))) al::onSwitchDeadOn(&((al::IUseStageSwitch&)*host));
    host->kill();
}

void BunbunNrvBattle1st::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((Bunbun*)a1->mHost, &sBunbunNrvBattle2nd);
}

void BunbunNrvBattle2nd::execute(al::NerveKeeper* a1)
{
    Bunbun* host = (Bunbun*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    BunbunStateBattleBase* stateBattle2nd = host->mStateBattle2nd;
    if (!stateBattle2nd->isDiePressDown()) {
        al::setNerve(host, &sBunbunNrvDie);
        return;
    }
    al::setNerve(host, &sBunbunNrvDiePressDown);
}

void BunbunNrvDemo::execute(al::NerveKeeper* a1)
{

}

void BunbunNrvDemoAppear::execute(al::NerveKeeper* a1)
{
    Bunbun* host = (Bunbun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startCamera(host->mDemoCamera);
        al::showModel(host);
        if (!host->mIsShortDemo) {
            al::tryStartAction(host, "DemoAppear");
        } else {
            al::tryStartAction(host, "DemoAppearShort");
        }
    }
    if (host->mBgmType != 0 || !al::isStep(host, 0x91)) {
        if (host->mBgmType == 1 && al::isStep(host, 0x91)) al::startSituationBgm("Bunbun", 0);
    } else {
        rp::startBgm("Boss");
    }
    if (!al::isActionEnd(host)) return;
    rp::endPuppet(&host->mPlayerPuppet);
    al::CameraTicket* demoCamera = host->mDemoCamera;
    if (demoCamera) {
        al::endCamera(demoCamera);
        al::startCamera(host->mDefaultCamera);
    }
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*host))) al::onStageSwitchA(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sBunbunNrvBattle1st);
}

void BunbunNrvDiePressDown::execute(al::NerveKeeper* a1)
{
    ((Bunbun*)a1->mHost)->exeDie();
}

void BunbunNrvWaitPuppet::execute(al::NerveKeeper* a1)
{
    Bunbun* host = (Bunbun*)a1->mHost;
    if (al::isFirstStep(host)) al::pauseStageBgm(0x2D);
    if (!rp::tryStartPuppet(&host->mPlayerPuppet)) return;
    rp::startPuppetAction(host->mPlayerPuppet, "WaitBattle");
    al::setNerve(host, &sBunbunNrvDemoAppear);
}
