#include "MapObj/Plant.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemType.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/PlantNrvBlowDown.hpp"
#include "Library/Nerve/PlantNrvBreak.hpp"
#include "Library/Nerve/PlantNrvReaction.hpp"
#include "Library/Nerve/PlantNrvTrampled.hpp"
#include "Library/Nerve/PlantNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/SafeString.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Npc/Kinopio.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::isMsg51(u32 msg)
{
    return (s32)msg == 0x33 ? 1 : 0;
}

void rp::appearItemPopUpAboveByMsg(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat, u32 msg)
{
    if (itemType == cItemType_PopCoin) {
        rp::appearCoinByMsg(actor, trans, msg);
        return;
    }
    rp::appearItemPopUpAbove(itemType, actor, trans, quat);
}

ItemType rp::initItemAndCountUpCoinByObjectName(al::LiveActor* actor, const al::ActorInitInfo& info, const char* prefix)
{
    const char* objectName;
    s32 itemName[2];
    ItemType itemType;
    objectName = NULL;
    al::tryGetObjectName(&objectName, info);
    if (objectName) {
        u32 prefixLength = strlen(prefix);
        if (prefixLength <= strlen(objectName)) {
            u32 prefixLength2 = strlen(prefix);
            sead::constructSafeString(((sead::SafeString*)itemName), &objectName[prefixLength2]);
            itemType = rp::findItemType(((sead::SafeString*)itemName)->cstr());
            goto L22;
        }
    }
    itemType = cItemType_None;
L22:;
    rp::initItem(actor, info, itemType);
    if (itemType == cItemType_PopCoin) {
        al::ISceneObj* itemDirector = al::getSceneObj(cSceneObjId_ItemDirector);
        ((ItemDirector*)itemDirector)->registerCountUpCoin(actor, actor->mActorName, 1, info);
    }
    return itemType;
}

bool Plant::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    al::LiveActor* traceModel;
    if (!al::isSensorEnemyBody(self)) {
        if (rp::isMsgPlayerHipDropAll(msg) && !al::isNerve(this, &sPlantNrvBlowDown) && !al::isNerve(this, &sPlantNrvBreak)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            traceModel = mTraceModel;
            if (traceModel) goto L1A;
            goto L42;
        }
        if (al::isMsgPlayerTrample(msg) && !al::isNerve(this, &sPlantNrvBlowDown) && !al::isNerve(this, &sPlantNrvBreak) && (!al::isNerve(this, &sPlantNrvTrampled) || al::isGreaterStep(this, 5))) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::setNerve(this, &sPlantNrvTrampled);
            return true;
        }
        if (!rp::isMsgBlowDown(msg)) {
            isReceived = rp::isMsgRollingAttack15(msg);
            if (!isReceived) return isReceived;
        }
        if (!al::isNerve(this, &sPlantNrvBlowDown) && !al::isNerve(this, &sPlantNrvBreak)) {
            al::LiveActor* blowDownTraceModel = mTraceModel;
            if (blowDownTraceModel) blowDownTraceModel->appear();
            rp::startHitReactionAttackerByMsg(msg, self, other);
            if (!rp::isMsgRollingAttack15(msg)) {
                rp::startHitReactionBlowHitByMsg(msg, this, other, self);
            } else {
                al::startHitReactionBlowHitDirect(this, other, self);
            }
            mAttackMsg = msg;
            mStateBlowDown->setBlowDirFromSensor(other);
            al::onCollide(this);
            al::setNerve(this, &sPlantNrvBlowDown);
            return true;
        }
    } else if (al::isMsg51(msg) && !al::isNerve(this, &sPlantNrvBlowDown) && !al::isNerve(this, &sPlantNrvBreak)) {
        traceModel = mTraceModel;
        if (!traceModel) goto L42;
        goto L1A;
    }
    return false;
L1A:;
    traceModel->appear();
L42:;
    al::setNerve(this, &sPlantNrvBreak);
    isReceived = true;
    return isReceived;
}

void Plant::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sPlantNrvBlowDown) || al::isNerve(this, &sPlantNrvBreak) || !al::isSensorEnemyBody(self)) return;
    al::sendMsg41(other, self);
}

void Plant::init(const al::ActorInitInfo& info)
{
    s32 colorIndex;
    s32 isExistPot[5];
    s32 isExistTrace[1];
    al::LiveActor* potModel;
    al::initActorWithArchiveName(this, info, "Plant", NULL);
    al::initNerve(this, &sPlantNrvWait, 1);
    sead::Quatf* quat = &al::getQuat(this);
    f32 quatX = quat->x;
    f32 quatY = quat->y;
    f32 quatZ = quat->z;
    mInitQuat.w = quat->w;
    mInitQuat.x = quatX;
    mInitQuat.y = quatY;
    mInitQuat.z = quatZ;
    al::rotateQuatYDirRandomDegree(this);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sPlantNrvBlowDown, "state:BlowDown");
    mItemType = rp::initItemAndCountUpCoinByObjectName(this, info, "Plant");
    colorIndex = 0;
    al::tryGetArg0(&colorIndex, info);
    if (al::tryStartMclAnimIfExist(this, "Color")) {
        f32 colorFrameMax = al::getMclAnimFrameMax(this);
        s32 argColorIndex = colorIndex;
        s32 clampedColorIndex = toInt(colorFrameMax);
        if (argColorIndex > clampedColorIndex) {
            colorIndex = clampedColorIndex;
        } else {
            clampedColorIndex = argColorIndex;
        }
        if (clampedColorIndex < 0) colorIndex = 0;
        al::setMclAnimFrameAndStop(this, (f32)colorIndex);
    }
    field<u8>(isExistPot, 0x0) = 0;
    al::tryGetArg1((bool*)isExistPot, info);
    if (field<u8>(isExistPot, 0x0) != 0) {
        potModel = new al::LiveActor("\224\253\203\202\203\146\203\213" /* 鉢モデル */);
        al::initActorWithArchiveName(potModel, info, "FlowerPot", NULL);
        vcall<void>(potModel, 0x10);
    }
    field<u8>(isExistTrace, 0x0) = 1;
    al::tryGetArg2((bool*)isExistTrace, info);
    if (field<u8>(isExistTrace, 0x0) != 0) {
        mTraceModel = new al::LiveActor("\220\325" /* 跡 */);
        al::initActorWithArchiveName(mTraceModel, info, "PlantTrace", NULL);
        al::LiveActor* traceModel = mTraceModel;
        traceModel->makeActorDead();
    }
    makeActorAppeared();
    al::offCollide(this);
}

Plant::Plant(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 unitY = flt((s32)data_00430504);
    f32 unitZ = data_00430508;
    f32 unitW = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = unitY;
    mInitQuat.z = unitZ;
    mInitQuat.w = unitW;
    mTraceModel = NULL;
    mStateBlowDown = NULL;
    mItemType = cItemType_None;
    mAttackMsg = -1;
}

f32 al::getMclAnimFrameMax(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMclAnim->mAnimObj->mAnimFrameController.mEndFrame;
}

void PlantNrvWait::execute(al::NerveKeeper* a1)
{
    Plant* host = (Plant*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void PlantNrvBreak::execute(al::NerveKeeper* a1)
{
    Plant* host = (Plant*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Break");
    if (!al::isActionEnd(host)) return;
    sead::Quatf* quat = &al::getQuat(host);
    sead::Vector3f* trans = &al::getTrans(host);
    rp::appearItemPopUpAbove(host->mItemType, host, *trans, *quat);
    rp::startItemAppearSe(host->mItemType, host);
    host->kill();
}

void PlantNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Plant* host = (Plant*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    sead::Quatf* quat = &al::getQuat(host);
    sead::Vector3f* trans = &al::getTrans(host);
    rp::appearItemPopUpAboveByMsg(host->mItemType, host, *trans, *quat, host->mAttackMsg);
    rp::startItemAppearSe(host->mItemType, host);
    host->kill();
}

void PlantNrvReaction::execute(al::NerveKeeper* a1)
{
    Plant* host = (Plant*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Reaction");
}

void PlantNrvTrampled::execute(al::NerveKeeper* a1)
{
    Plant* host = (Plant*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Trampled");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPlantNrvWait);
}
