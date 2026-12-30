#include "Enemy/GororiGeneratorParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Gorori.hpp"
#include "Enemy/GororiGenerator.hpp"
#include "Enemy/GororiGeneratorFunctor.hpp"
#include "Enemy/GororiHolder.hpp"
#include "Enemy/GororiParts.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/GororiGeneratorNrvLoad.hpp"
#include "Library/Nerve/GororiGeneratorNrvReload.hpp"
#include "Library/Nerve/GororiGeneratorNrvSearch.hpp"
#include "Library/Nerve/GororiGeneratorNrvStandBy.hpp"
#include "Library/Nerve/GororiGeneratorNrvStop.hpp"
#include "Library/Nerve/GororiGeneratorNrvWait.hpp"
#include "Library/Nerve/GororiNrvMove.hpp"
#include "Library/Nerve/GororiNrvPrepare.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

extern s32 data_003BB148;
extern s32 data_003BB14C;
extern u8 data_003BB150[];

void GororiGeneratorNrvReload::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    sead::Vector3f jointScale;
    sead::Vector3f playerDir;
    f32 w;
    GororiGenerator* host = (GororiGenerator*)a1->mHost;
    bool isStart = al::isFirstStep(host);
    if (isStart) {
        Gorori* freeGorori = host->mGororiHolder->getFreeGorori();
        host->mGorori = freeGorori;
        freeGorori->mGenerator = host;
        sead::Vector3f* trans = &al::getTrans(host);
        al::setTrans(host->mGorori, *trans);
        sead::Quatf* gororiQuat = al::getQuatPtr(host->mGorori);
        sead::Quatf* quat = &al::getQuat(host);
        w = quat->w;
        copy<3>(gororiQuat, quat);
        gororiQuat->w = w;
        al::tryStartAction(host->mGorori, field<u8>(host, 0x5D) == 1 ? "ReloadAir" : "Reload");
        Gorori* gorori = host->mGorori;
        gorori->appear();
        host->mGorori->setSpeed(toInt(host->mGororiSpeed));
        if (field<u8>(host, 0x5D) == 1) al::emitEffect(&((al::IUseEffectKeeper&)*host), "Reload", NULL);
        host->mGororiRadius = al::getSensorRadius(host->mGorori);
        al::invalidateHitSensors(host->mGorori);
        if (!host->mIsAlwaysInvalidClipping) al::invalidateClipping(host);
    }
    if (field<u8>(host, 0x5D) == 1) {
        al::calcMtxScale(&jointScale, *al::getJointMtxPtr(host->mGorori, "Gorori"));
        f32 sensorRadius = host->mGororiRadius * jointScale.x;
        bool v22 = al::isGreaterStep(host, 2);
        if (v22 && sensorRadius > 20.0f && al::getSensorRadius(host->mGorori) <= 20.0f) al::validateHitSensors(host->mGorori);
        al::setSensorRadius(host->mGorori, "Body", sensorRadius);
    }
    if (field<u8>(host, 0x5D) == 0) {
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        vector.setSub(*playerTrans, al::getTrans(host));
        f32 z = vector.z;
        playerDir.x = vector.x;
        playerDir.z = z;
        playerDir.y = 0.0f;
        al::normalize(&playerDir);
        al::turnQuatToDirection(host, playerDir, 5.0f);
    }
    sead::Quatf* quatf3 = al::getQuatPtr(host->mGorori);
    sead::Quatf* quatf4 = &al::getQuat(host);
    f32 w2 = quatf4->w;
    copy<3>(quatf3, quatf4);
    quatf3->w = w2;
    bool v32 = host->mGorori->isPrepare();
    if (v32) return;
    al::validateHitSensors(host->mGorori);
    al::setSensorRadius(host->mGorori, "Body", host->mGororiRadius);
    bool isAlwaysInvalidClipping = host->mIsAlwaysInvalidClipping;
    host->mGorori = NULL;
    if (!isAlwaysInvalidClipping) al::validateClipping(host);
    al::setNerve(host, &sGororiGeneratorNrvWait);
}

void GororiGenerator::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector2;
    const char* objectName;
    al::FunctorBase functorBase2;
    sead::Vector3f frontOffset;
    sead::Vector3f vector;
    al::FunctorBase functorBase;
    sead::Vector3f muzzleTrans;
    s32 b3c;
    sead::Vector3f frontDir;
    GororiHolder* gororiHolder;
    al::initActorPoseTQSV(this);
    objectName = NULL;
    al::tryGetObjectName(&objectName, info);
    const char* objectName2 = objectName;
    if (!al::isEqualString(objectName2, "GororiSearchGenerator") && !al::isEqualString(objectName2, "GororiBigSearchGenerator")) {
        const char* objectName3 = objectName;
        if (!al::isEqualString(objectName3, "GororiGeneratorAir") && !al::isEqualString(objectName3, "GororiBigGeneratorAir")) {
            field<u8>(this, 0x5D) = -1;
        } else {
            field<u8>(this, 0x5D) = 1;
        }
    } else {
        field<u8>(this, 0x5D) = 0;
    }
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo;
    actorInitInfo.initViewIdHost(&byamlIter, info);
    const char* objectName4 = objectName;
    if (!al::isEqualString(objectName4, "GororiBigGenerator") && !al::isEqualString(objectName4, "GororiBigGeneratorAir") && !al::isEqualString(objectName4, "GororiBigSearchGenerator")) {
        gororiHolder = rp::createGororiHolder(actorInitInfo);
    } else {
        gororiHolder = rp::createGororiBigHolder(actorInitInfo);
    }
    mGororiHolder = gororiHolder;
    if (field<u8>(this, 0x5D) == 0) {
        al::initActor(this, info);
    } else {
        al::initActor(this, info);
        al::calcFrontDir(&frontDir, this);
        f32 gororiRadius = al::getSensorRadius(mGororiHolder->getFreeGorori());
        sead::Vector3f* trans = &al::getTrans(this);
        vector.setMul(frontDir, gororiRadius);
        frontOffset = vector;
        vector2.setSub(*trans, frontOffset);
        muzzleTrans = vector2;
        al::setTrans(this, muzzleTrans);
    }
    const char* objectName5 = objectName;
    if (!al::isEqualString(objectName5, "GororiBigGenerator") && !al::isEqualString(objectName5, "GororiBigGeneratorAir") && !al::isEqualString(objectName5, "GororiBigSearchGenerator")) {
        rp::registerCountUpCoin(this, "\203\123\203\215\203\212\203\172\203\213\203\137" /* ゴロリホルダ */, info, 3);
        rp::registerPopCoin_002CCB0C(this, "\203\123\203\215\203\212\203\172\203\213\203\137" /* ゴロリホルダ */, info, 3);
    } else {
        rp::registerCountUpCoin(this, "\203\123\203\215\203\212\203\172\203\213\203\137" /* ゴロリホルダ */, info, 9);
    }
    al::tryGetArg0(&mGororiSpeed, info);
    al::tryGetArg1(&mInterval, info);
    al::tryGetArg2(&mSearchTime, info);
    b3c = -1;
    al::tryGetArg3(&b3c, info);
    s32 v44 = b3c;
    if (v44 > 0) mShadowDistance = (f32)v44;
    mIsAlwaysInvalidClipping = mFlags.mIsInvalidClipping;
    al::initNerve(this, &sGororiGeneratorNrvWait, 0);
    copy<2>(&functorBase2.mFunction, (void*)data_003BB150);
    field<s32>(&functorBase2, 0x0) = (s32)data_003D5C1C;
    functorBase2.mObject = this;
    s32 v47 = data_003BB148;
    s32 v48 = data_003BB14C;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5C1C;
    functorBase.mObject = this;
    functorBase.mFunction = v47;
    functorBase.mFunctionAdjustment = v48;
    if (al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), functorBase, functorBase2)) al::setNerve(this, &sGororiGeneratorNrvStandBy);
    makeActorAppeared();
}

void GororiGeneratorNrvLoad::execute(al::NerveKeeper* a1)
{
    GororiGenerator* host = (GororiGenerator*)a1->mHost;
    bool isStart = al::isFirstStep(host);
    if (isStart) {
        Gorori* freeGorori = host->mGororiHolder->getFreeGorori();
        host->mGorori = freeGorori;
        freeGorori->mGenerator = host;
        sead::Vector3f* trans = &al::getTrans(host);
        al::setTrans(host->mGorori, *trans);
        sead::Quatf* gororiQuat = al::getQuatPtr(host->mGorori);
        sead::Quatf* quat = &al::getQuat(host);
        f32 w = quat->w;
        copy<3>(gororiQuat, quat);
        gororiQuat->w = w;
        al::tryStartAction(host->mGorori, field<u8>(host, 0x5D) == 1 ? "ReloadAir" : "Reload");
        Gorori* gorori = host->mGorori;
        gorori->appear();
        host->mGorori->setSpeed(toInt(host->mGororiSpeed));
        al::hideShadowKeeper(host->mGorori);
    }
    sead::Matrix34f* matrix34f = al::getJointMtxPtr(host, "GororiPosition");
    al::updatePoseMtx(host->mGorori, matrix34f);
    bool v18 = al::isActionEnd(host);
    if (!v18) return;
    al::validateShadow(host->mGorori);
    host->mGorori->startMove();
    al::setNerve(host, &sGororiGeneratorNrvWait);
}

GororiGenerator::GororiGenerator(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    field<u8>(this, 0x5D) = 0xFF;
    mGororiHolder = NULL;
    mGorori = NULL;
    mInterval = 0x5A;
    mSearchTime = 0x3C;
    mGororiSpeed = 8.0f;
    mGororiRadius = 0.0f;
    mAppearedCoinNum = 0;
    mShadowDistance = 1000.0f;
    mIsRequestStart = false;
    mIsRequestStop = false;
    mIsAlwaysInvalidClipping = false;
}

void rp::registerPopCoin_002CCB0C(al::LiveActor* actor, const char* name, const al::ActorInitInfo& info, s32 num)
{
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerPopCoin(actor, name, num, info);
}

GororiHolder* rp::createGororiHolder(const al::ActorInitInfo& info)
{
    GororiHolder* p2;
    if (al::isExistSceneObj(cSceneObjId_GororiHolder)) return (GororiHolder*)al::getSceneObj(cSceneObjId_GororiHolder);
    p2 = new GororiHolder(0x18, false, info);
    al::setSceneObj((al::ISceneObj*)p2, cSceneObjId_GororiHolder);
    return p2;
}

void rp::registerCountUpCoin(al::LiveActor* actor, const char* name, const al::ActorInitInfo& info, s32 num)
{
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerCountUpCoin(actor, name, num, info);
}

GororiHolder* rp::createGororiBigHolder(const al::ActorInitInfo& info)
{
    GororiHolder* p2;
    if (al::isExistSceneObj(cSceneObjId_GororiBigHolder)) return (GororiHolder*)al::getSceneObj(cSceneObjId_GororiBigHolder);
    p2 = new GororiHolder(16, true, info);
    al::setSceneObj((al::ISceneObj*)p2, cSceneObjId_GororiBigHolder);
    return p2;
}

void Gorori::setSpeed(s32 speed)
{
    mSpeed = (f32)speed;
    f32 x = al::getSensorRadius(this);
    mFilterStep = toInt(x * 2.0f / mSpeed);
}

void Gorori::startMove()
{
    if (!al::isNerve(this, &sGororiNrvPrepare)) return;
    al::setNerve(this, &sGororiNrvMove);
}

void GororiGeneratorNrvWait::execute(al::NerveKeeper* a1)
{
    GororiGenerator* host = (GororiGenerator*)a1->mHost;
    if (host->mIsRequestStop) {
        host->mIsRequestStop = false;
        al::setNerve(host, &sGororiGeneratorNrvStop);
        return;
    }
    if (!al::isGreaterStep(host, host->mInterval)) return;
    if (field<u8>(host, 0x5D) == 0) {
        al::setNerve(host, &sGororiGeneratorNrvSearch);
        return;
    }
    al::setNerve(host, &sGororiGeneratorNrvReload);
}

void GororiGeneratorNrvSearch::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerDirH;
    sead::Vector3f playerOffset;
    GororiGenerator* host = (GororiGenerator*)a1->mHost;
    if (host->mIsRequestStop) {
        host->mIsRequestStop = false;
        al::setNerve(host, &sGororiGeneratorNrvStop);
        return;
    }
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    playerOffset.setSub(*playerTrans, al::getTrans(host));
    f32 z = playerOffset.z;
    playerDirH.x = playerOffset.x;
    playerDirH.z = z;
    playerDirH.y = 0.0f;
    al::normalize(&playerDirH);
    f32 pitch = 1.0f;
    if (al::turnQuatToDirection(host, playerDirH, 5.0f)) pitch = 0.7f;
    al::setSePitch(al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvGororiShooterMove", 2), pitch);
    if (!al::isGreaterStep(host, host->mSearchTime)) return;
    al::tryStartAction(host, "Load");
    al::setNerve(host, &sGororiGeneratorNrvLoad);
}

void GororiGeneratorNrvStop::execute(al::NerveKeeper* a1)
{
    GororiGenerator* host = (GororiGenerator*)a1->mHost;
    if (host->mIsRequestStart) {
        host->mIsRequestStart = false;
        if (field<u8>(host, 0x5D) == 0 && !al::isNerve(host, &sGororiGeneratorNrvSearch)) {
            al::setNerve(host, &sGororiGeneratorNrvSearch);
            return;
        }
        if (!al::isNerve(host, &sGororiGeneratorNrvReload)) al::setNerve(host, &sGororiGeneratorNrvReload);
    }
}

void GororiGeneratorNrvStandBy::execute(al::NerveKeeper* a1)
{
    GororiGenerator* host = (GororiGenerator*)a1->mHost;
    if (!host->mIsRequestStart) return;
    u8 v = field<u8>(host, 0x5D);
    host->mIsRequestStart = false;
    if (v != 0) {
        al::setNerve(host, &sGororiGeneratorNrvReload);
        return;
    }
    al::tryStartAction(host, "Load");
    al::setNerve(host, &sGororiGeneratorNrvLoad);
}

bool Gorori::isPrepare()
{
    return al::isNerve(this, &sGororiNrvPrepare);
}
