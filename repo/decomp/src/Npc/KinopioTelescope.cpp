#include "Npc/KinopioTelescope.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CoinCollect.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectIsEmitting.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CoinCollectNrvThrow.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/KinopioTelescopeNrvAppeal.hpp"
#include "Library/Nerve/KinopioTelescopeNrvDisappear.hpp"
#include "Library/Nerve/KinopioTelescopeNrvEnd.hpp"
#include "Library/Nerve/KinopioTelescopeNrvHelp.hpp"
#include "Library/Nerve/KinopioTelescopeNrvJump.hpp"
#include "Library/Nerve/KinopioTelescopeNrvLand.hpp"
#include "Library/Nerve/KinopioTelescopeNrvPropellerFly.hpp"
#include "Library/Nerve/KinopioTelescopeNrvRailAppeal.hpp"
#include "Library/Nerve/KinopioTelescopeNrvRailWait.hpp"
#include "Library/Nerve/KinopioTelescopeNrvTakeOutCoinCollect.hpp"
#include "Library/Nerve/KinopioTelescopeNrvTakeOutKinokoSuper.hpp"
#include "Library/Nerve/KinopioTelescopeNrvTakeOutOneUp.hpp"
#include "Library/Nerve/KinopioTelescopeNrvTakeOutSuperStar.hpp"
#include "Library/Nerve/KinopioTelescopeNrvWaitFound.hpp"
#include "Library/Nerve/KinopioTelescopeNrvWalk.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailPoint.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "Library/Rail/RailPointArg7.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescopeStateWaitFound.hpp"
#include "Npc/KinopioTelescopeThrowItem.hpp"
#include "Npc/KinopioTelescopeType.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CoinCollect::appearThrow(const sead::Vector3f& startTrans)
{
    al::invalidateClipping(this);
    mThrowStartTrans = startTrans;
    *al::getTransPtr(this) = mThrowStartTrans;
    appear();
    al::setNerve(this, &sCoinCollectNrvThrow);
}

void KinopioPropeller::rotateFast()
{
    al::setSklAnimFrameRate(mPropellerModel, 0, 5.0f);
}

void KinopioPropeller::rotateSlow()
{
    al::setSklAnimFrameRate(mPropellerModel, 0, 1.0f);
}

void KinopioTelescopeNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) {
        al::tryStartAction(host, "Jump");
        s32 voiceType = al::getRailPointArg6(host, host->mRailPointNo);
        if (voiceType != -1 && voiceType != 0) {
            if (voiceType == 1) {
                al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioFallFar");
            } else if (voiceType == 2) {
                al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioFallWahooFar");
            }
        }
        KinopioPropeller* propeller = host->mPropeller;
        if (propeller) propeller->rotateFast();
    }
    al::turnToRailDir(host, 8.0f);
    vector4 = *&sead::Vector3f::zero;
    al::calcRailPointPos(&vector4, host, host->mRailPointNo);
    vector3 = *&sead::Vector3f::zero;
    al::calcRailPointPos(&vector3, host, host->mRailPointNo + 1);
    s32 jumpStepArg = al::getRailPointArg1(host, host->mRailPointNo);
    s32 jumpStep = jumpStepArg < 0 ? 0xF : jumpStepArg;
    f32 rate = al::calcNerveRate(host, jumpStep);
    al::lerpVec(al::getTransPtr(host), vector4, vector3, rate);
    f32 jumpHeight = vector4.y < vector3.y ? 150.0f : 300.0f;
    s32 isLowJump = al::getRailPointArg2(host, host->mRailPointNo);
    if (isLowJump >= 0) jumpHeight = 150.0f;
    f32* transY = &al::getTransPtr(host)->y;
    f32 arc = sinF(rate * 180.0f * 0.017453292f);
    *transY = *transY + jumpHeight * arc;
    bool v26 = al::isStep(host, jumpStep);
    if (v26) {
        host->mRailPointNo++;
        al::setNerve(host, &sKinopioTelescopeNrvLand);
    }
}

void KinopioTelescopeNrvWalk::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Walk");
        if (host->mRailPointNo == 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioLalaFar");
    }
    if (al::isInAreaObj("WaterFallArea", al::getTrans(host)) && !al::isEffectEmitting(&((al::IUseEffectKeeper&)*host), "FallSplash")) {
        al::emitEffect(&((al::IUseEffectKeeper&)*host), "FallSplash", NULL);
    } else if (!al::isInAreaObj("WaterFallArea", al::getTrans(host)) && al::isEffectEmitting(&((al::IUseEffectKeeper&)*host), "FallSplash")) {
        al::deleteEffect(&((al::IUseEffectKeeper&)*host), "FallSplash");
    }
    if (al::getRailPointArg7(host, host->mRailPointNo) < 0) al::turnToRailDir(host, 8.0f);
    al::moveSyncRail(host, 10.0f);
    host->tryChangeNerveByRailPoint();
}

void KinopioTelescope::makeActorDead()
{
    al::tryKillEmitterAndParticleAll(&((al::IUseEffectKeeper&)*this));
    al::LiveActor::makeActorDead();
}

void KinopioTelescopeNrvTakeOutCoinCollect::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "TakeOut");
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioLalaFar");
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSmLvKinopioItemThrow");
        sead::Vector3f* vector3f = &al::getTrans(host);
        vector3.x = 0.0f;
        vector3.y = 100.0f;
        vector3.z = 0.0f;
        vector.setAdd(*vector3f, vector3);
        vector2 = vector;
        host->mCoinCollect->appearThrow(vector2);
    }
    if (!al::isActionEnd(host)) return;
    al::tryStartAction(host, "Appeal");
    al::setNerve(host, &sKinopioTelescopeNrvEnd);
}

void KinopioTelescopeNrvPropellerFly::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Jump");
        KinopioPropeller* propeller = host->mPropeller;
        if (propeller) {
            propeller->rotateFast();
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioYahooFar");
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSmKinopioPropellerFlyStart");
        }
    }
    if (al::getRailPointArg7(host, host->mRailPointNo) < 0) al::turnToRailDir(host, 8.0f);
    s32 flyStepArg = al::getRailPointArg1(host, host->mRailPointNo);
    s32 flyStep = flyStepArg;
    s32 railPointNo = host->mRailPointNo;
    if (flyStepArg < 0) flyStep = 0xF;
    al::moveSyncRail(host, al::calcRailSectionLength(host, railPointNo) / (f32)flyStep);
    if (!host->tryChangeNerveByRailPoint()) return;
    al::setNerve(host, &sKinopioTelescopeNrvLand);
}

void KinopioTelescope::makeActorAppeared()
{
    if (!al::isNerve(this, &sKinopioTelescopeNrvDisappear)) {
        al::LiveActor::makeActorAppeared();
        if (al::isNerve(this, &sKinopioTelescopeNrvWaitFound)) {
            al::setNerve(this, &sKinopioTelescopeNrvWaitFound);
            return;
        }
        if (al::isNerve(this, &sKinopioTelescopeNrvRailAppeal)) al::setNerve(this, &sKinopioTelescopeNrvRailAppeal);
    }
}

bool KinopioTelescope::tryChangeNerveByRailPoint()
{
    s32 pointNo = al::getRailPointNo(this);
    if (mRailPointNo != pointNo) {
        mRailPointNo = pointNo;
        s32 moveType = al::getRailPointArg0(this, pointNo);
        if (moveType == 0) {
            al::setNerve(this, &sKinopioTelescopeNrvWalk);
            return true;
        }
        if (moveType == 1) {
            al::setNerve(this, &sKinopioTelescopeNrvJump);
            return true;
        }
        if (moveType == 2) {
            al::setNerve(this, &sKinopioTelescopeNrvRailAppeal);
            return true;
        }
        if (moveType == 3) {
            al::setNerve(this, &sKinopioTelescopeNrvRailWait);
            return true;
        }
        if (moveType == 4) {
            al::setNerve(this, &sKinopioTelescopeNrvDisappear);
            return true;
        }
        if (moveType == 5) {
            al::setNerve(this, &sKinopioTelescopeNrvPropellerFly);
            return true;
        }
    }
    return false;
}

void KinopioTelescope::init(const al::ActorInitInfo& info)
{
    s32 colorFrame;
    s32 heySeType;
    s32 isPropeller[1];
    const char* heySeName;
    al::initActorWithArchiveName(this, info, "Kinopio", NULL);
    colorFrame = 0;
    al::tryGetArg0(&colorFrame, info);
    al::startMclAnimAndSetFrameAndStop(this, "Color", (f32)colorFrame);
    al::tryGetArg3(&mIsEmitLookAt, info);
    heySeType = -1;
    al::tryGetArg4(&heySeType, info);
    switch (heySeType + 1) {
    case 2:
        heySeName = "SeSvKinopioHeyFar";
        break;
    case 3:
        heySeName = "SeSvKinopioHeyFarPlural1";
        break;
    case 4:
        mHeySeName = "SeSvKinopioHeyFarPlural2";
        goto L2F;
    case 0: case 1: default:
        goto L2F;
    }
    mHeySeName = heySeName;
L2F:;
    field<u8>(isPropeller, 0x0) = 0;
    al::tryGetArg5((bool*)isPropeller, info);
    if (field<u8>(isPropeller, 0x0) != 0) {
        mPropeller = new KinopioPropeller(this, info);
    }
    al::tryGetArg6(&mJudgeRadius, info);
    al::tryGetArg7((s32*)&mType, info);
    KinopioTelescopeType type = mType;
    if (type == cKinopioTelescopeType_OneUp) {
        rp::initItemOneUp(this, info, 1);
    } else if (type == cKinopioTelescopeType_CoinCollect) {
        CoinCollect* coinCollect_ = new CoinCollect("\203\130\203\136\201\133\203\201\203\137\203\213\201\151\203\114\203\155\203\163\203\111\217\212\216\235\201\152" /* スターメダル（キノピオ所持） */);
        mCoinCollect = coinCollect_;
        al::initLinksActor((al::LiveActor*)coinCollect_, info, 0);
        CoinCollect* coinCollect7 = mCoinCollect;
        coinCollect7->makeActorDead();
    } else if (type == cKinopioTelescopeType_Rail) {
        initRailKeeper(info);
    } else if (type == cKinopioTelescopeType_KinokoSuper) {
        rp::initItemKinokoSuper(this, info);
    } else if (type == cKinopioTelescopeType_SuperStar) {
        rp::initItemSuperStar(this, info);
    }
    al::initStageSwitchWriteB(&((al::IUseStageSwitch&)*this), info);
    al::invalidateClipping(this);
    if (mPropeller || mType != cKinopioTelescopeType_Rail) al::hideShadow(this);
    mHelpSeRepeater = new SeRepeater(0x5A, 0x96);
    al::initNerve(this, &sKinopioTelescopeNrvWaitFound, 1);
    KinopioTelescopeStateWaitFound* waitFoundState = new KinopioTelescopeStateWaitFound(this, mJudgeRadius);
    al::initNerveState(this, (al::NerveStateBase*)waitFoundState, &sKinopioTelescopeNrvWaitFound, "[State] \226\135\211\223\213\276\224\273\222\350" /* [State] 望遠鏡判定 */);
    makeActorDead();
}

void KinopioTelescopeNrvWaitFound::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        KinopioTelescopeType type = host->mType;
        if (type == cKinopioTelescopeType_Help) {
            al::tryStartAction(host, "Scare");
        } else if (type == cKinopioTelescopeType_Rail) {
            host->mRailPointNo = al::getRailPointNo(host);
            al::tryStartAction(host, "Appeal");
        } else {
            al::tryStartAction(host, "Wait");
        }
        if (host->mIsEmitLookAt) al::emitEffect(&((al::IUseEffectKeeper&)*host), "LookAt", NULL);
    }
    if (host->mHeySeName && al::isGreaterEqualStep(host, 0x1E)) {
        if (host->mHeySeTimer == 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), host->mHeySeName);
        s32 v13 = host->mHeySeTimer + 1;
        host->mHeySeTimer = v13;
        if (v13 >= 0x96) host->mHeySeTimer = 0;
    }
    if (al::updateNerveState(host)) {
        if (host->mIsEmitLookAt) al::deleteEffect(&((al::IUseEffectKeeper&)*host), "LookAt");
        if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*host))) al::onStageSwitchB(&((al::IUseStageSwitch&)*host));
        KinopioTelescopeType type2 = host->mType;
        if (type2 == cKinopioTelescopeType_Help) {
            al::setNerve(host, &sKinopioTelescopeNrvHelp);
            return;
        }
        if (type2 == cKinopioTelescopeType_OneUp) {
            al::setNerve(host, &sKinopioTelescopeNrvTakeOutOneUp);
            return;
        }
        if (type2 == cKinopioTelescopeType_CoinCollect) {
            al::setNerve(host, &sKinopioTelescopeNrvTakeOutCoinCollect);
            return;
        }
        if (type2 == cKinopioTelescopeType_Rail) {
            al::setNerve(host, &sKinopioTelescopeNrvWalk);
            return;
        }
        if (type2 == cKinopioTelescopeType_KinokoSuper) {
            al::setNerve(host, &sKinopioTelescopeNrvTakeOutKinokoSuper);
            return;
        }
        if (type2 == cKinopioTelescopeType_SuperStar) {
            al::setNerve(host, &sKinopioTelescopeNrvTakeOutSuperStar);
            return;
        }
        if (type2 == cKinopioTelescopeType_Appeal) al::setNerve(host, &sKinopioTelescopeNrvAppeal);
    }
}

void KinopioTelescope::calcAnim()
{
    al::LiveActor::calcAnim();
    KinopioPropeller* propeller = mPropeller;
    if (!propeller) return;
    propeller->updateMtx();
}

KinopioTelescope::KinopioTelescope(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mType = cKinopioTelescopeType_Help;
    mJudgeRadius = 40.0f;
    mCoinCollect = NULL;
    mRailPointNo = -1;
    mPropeller = NULL;
    mIsEmitLookAt = false;
    mHeySeName = NULL;
    mHeySeTimer = 0;
    mHelpSeRepeater = NULL;
}

s32 al::getRailPointArg2(al::LiveActor* actor, s32 pointNo)
{
    s32 b8;
    s32 v = -1;
    al::ByamlIter* pointIters = actor->mRailKeeper->mRail->mPointIters[pointNo];
    if (pointIters) {
        b8 = v;
        pointIters->tryGetIntByKey(&b8, "Arg2");
        v = b8;
    }
    return v;
}

s32 al::getRailPointArg6(al::LiveActor* actor, s32 pointNo)
{
    s32 b8;
    s32 v = -1;
    al::ByamlIter* pointIters = actor->mRailKeeper->mRail->mPointIters[pointNo];
    if (pointIters) {
        b8 = v;
        pointIters->tryGetIntByKey(&b8, "Arg6");
        v = b8;
    }
    return v;
}

void KinopioTelescopeNrvTakeOutSuperStar::execute(al::NerveKeeper* a1)
{
    ((KinopioTelescope*)a1->mHost)->exeThrowItem();
}

f32 al::calcRailSectionLength(al::LiveActor* actor, s32 pointNo)
{
    return actor->mRailKeeper->mRail->mSections[pointNo].getLength();
}

void KinopioTelescopeNrvEnd::execute(al::NerveKeeper* a1)
{

}

void KinopioTelescopeNrvAppeal::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Appeal");
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioLalaFar");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKinopioTelescopeNrvEnd);
}

void KinopioTelescopeNrvHelp::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioWowFarRandWait");
    host->mHelpSeRepeater->update(&((al::IUseAudioKeeper&)*host), "SeSvKinopioHelpFar");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKinopioTelescopeNrvEnd);
}

void KinopioTelescopeNrvRailAppeal::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Appeal");
        if (host->mIsEmitLookAt) al::emitEffect(&((al::IUseEffectKeeper&)*host), "LookAt", NULL);
        host->mHeySeTimer = 0;
    }
    if (host->mHeySeName && al::isGreaterEqualStep(host, 0)) {
        if (host->mHeySeTimer == 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), host->mHeySeName);
        s32 v8 = host->mHeySeTimer + 1;
        host->mHeySeTimer = v8;
        if (v8 >= 0x96) host->mHeySeTimer = 0;
    }
}

void KinopioTelescopeNrvDisappear::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    host->kill();
}

void KinopioTelescopeNrvLand::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Land");
        KinopioPropeller* propeller = host->mPropeller;
        if (propeller) propeller->rotateSlow();
    }
    if (al::isActionEnd(host)) {
        al::setRailPosToNearestPos(host, al::getTrans(host));
        s32 moveType = al::getRailPointArg0(host, host->mRailPointNo);
        if (moveType == 0) {
            al::setNerve(host, &sKinopioTelescopeNrvWalk);
            return;
        }
        if (moveType == 1) {
            al::setNerve(host, &sKinopioTelescopeNrvJump);
            return;
        }
        if (moveType == 2) {
            al::setNerve(host, &sKinopioTelescopeNrvRailAppeal);
            return;
        }
        if (moveType == 3) {
            al::setNerve(host, &sKinopioTelescopeNrvRailWait);
            return;
        }
        if (moveType == 4) {
            al::setNerve(host, &sKinopioTelescopeNrvDisappear);
            return;
        }
        if (moveType == 5) al::setNerve(host, &sKinopioTelescopeNrvPropellerFly);
    }
}

void KinopioTelescopeNrvRailWait::execute(al::NerveKeeper* a1)
{
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) al::tryStartAction(host, "Wait");
    s32 waitStep = al::getRailPointArg1(host, host->mRailPointNo);
    bool v7 = al::isStep(host, waitStep < 0 ? 0xF : waitStep);
    if (!v7) return;
    al::setNerve(host, &sKinopioTelescopeNrvWalk);
}

void KinopioTelescopeNrvTakeOutOneUp::execute(al::NerveKeeper* a1)
{
    ((KinopioTelescope*)a1->mHost)->exeThrowItem();
}

void KinopioTelescopeNrvTakeOutKinokoSuper::execute(al::NerveKeeper* a1)
{
    ((KinopioTelescope*)a1->mHost)->exeThrowItem();
}
