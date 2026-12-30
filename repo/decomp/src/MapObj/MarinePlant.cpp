#include "MapObj/MarinePlant.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/KickKouraParts.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nerve/KoopaSwitchNrvEnd.hpp"
#include "Library/Nerve/LavaConveyerNrvStandBy.hpp"
#include "Library/Nerve/MarinePlantNrvReaction.hpp"
#include "Library/Nerve/MarinePlantNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "MapObj/LavaConveyer.hpp"
#include "MapObj/LavaConveyerParts.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool MarinePlant::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isSensorPlayer(other)) {
        if (al::isSensorName(self, "Fire") && al::isMsgPlayerFireBallAttack(msg)) {
            if (al::isNerve(this, &sMarinePlantNrvReaction) && al::isLessStep(this, 16)) return false;
            rp::startHitReactionAttackerByMsg(msg, self, other);
            goto L63;
        }
        if (al::isSensorName(self, "Body") && !mIsPlayerTouching && ((rp::isMsgItemGet(msg) && al::isVelocityFast(al::getPlayerActor(), 7.0f)) || al::isMsgPlayerTailAttack(msg))) {
            mIsPlayerTouching = true;
            if (al::isNerve(this, &sMarinePlantNrvReaction) && al::isLessStep(this, 16)) return false;
            al::setNerve(this, &sMarinePlantNrvReaction);
            return true;
        }
    }
    if (al::isMsg35(msg) && (!al::isNerve(this, &sMarinePlantNrvReaction) || !al::isLessStep(this, 16))) goto L63;
    return false;
L63:;
    al::setNerve(this, &sMarinePlantNrvReaction);
    return false;
}

void MarinePlant::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    s32 isRandomRotate[3];
    objectName = NULL;
    if (!al::tryGetObjectName(&objectName, info)) {
        kill();
        return;
    }
    if (!al::isEqualSubString(objectName, "MarinePlantGreen")) {
        if (al::isEqualSubString(objectName, "MarinePlant")) al::initActorWithArchiveName(this, info, "MarinePlant", NULL);
    } else {
        al::initActorWithArchiveName(this, info, "MarinePlantGreen", NULL);
    }
    if (!al::isEqualSubString(objectName, "Coinx3") && !al::isEqualSubString(objectName, "Coin") && al::isEqualSubString(objectName, "KinokoOneUp")) {
        mItemType = 2;
        mItemNum = 1;
        rp::initItemOneUp(this, info, 1);
    }
    sead::Quatf* quatf = &al::getQuat(this);
    mBaseQuat.x = quatf->x;
    mBaseQuat.y = quatf->y;
    mBaseQuat.z = quatf->z;
    mBaseQuat.w = quatf->w;
    field<u8>(isRandomRotate, 0x0) = 1;
    al::tryGetArg1((bool*)isRandomRotate, info);
    if (field<u8>(isRandomRotate, 0x0) != 0) al::rotateQuatYDirRandomDegree(this);
    al::initNerve(this, &sMarinePlantNrvWait, 1);
    al::startActionAtRandomFrame(this, "Wait");
    makeActorAppeared();
}

MarinePlant::MarinePlant(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mItemType = 0;
    mAppearedItemNum = 0;
    mItemNum = 0;
    mIsPlayerTouching = false;
    mBaseQuat = *&sead::Quatf::unit;
}

void LavaConveyer::startByStageSwitch()
{
    if (!al::isNerve(this, &sLavaConveyerNrvStandBy)) return;
    al::startNerveAction(this, "UpMove");
}

f32 al::getSklAnimFrameMax(al::LiveActor* actor, s32 index)
{
    return actor->mModelKeeper->mModelCtr->mSklAnim->getFrameMax(index);
}

void al::setSklAnimFrame(al::LiveActor* actor, s32 index, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrame(index, frame);
}

void al::startActionAtRandomFrame(al::LiveActor* actor, const char* actionName)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (!actorActionKeeper || !actorActionKeeper->startActionWithAnim(actionName)) {
        al::tryStartSklAnimIfExist(actor, actionName, 0);
        al::tryStartMatAnimIfExist(actor, actionName, 0);
        al::tryStartMclAnimIfExist(actor, actionName);
        al::tryStartMtpAnimIfExist(actor, actionName);
        al::tryStartMtsAnimIfExist(actor, actionName);
        al::tryStartVisAnimIfExist(actor, actionName);
    }
    al::setSklAnimFrame(actor, 0, (f32)toInt(al::getRandom(0.0f, al::getSklAnimFrameMax(actor, 0))));
}

void KoopaSwitchNrvEnd::execute(al::NerveKeeper* a1)
{
    KoopaSwitch* host = (KoopaSwitch*)a1->mHost;
    if (host->mPuppet && al::isFirstStep(host)) rp::startPuppetAction(host->mPuppet, sead::SafeString("WaitBattle"));
}

void MarinePlantNrvWait::execute(al::NerveKeeper* a1)
{
    MarinePlant* host = (MarinePlant*)a1->mHost;
    if (al::isFirstStep(host) && !al::isSklAnimPlaying(host, "Wait", 0)) al::tryStartAction(host, "Wait");
    if (host->mIsPlayerTouching && (!al::isNear(host, al::getPlayerActor(), 70.0f) || al::isVelocitySlow(al::getPlayerActor(), 1.5f))) host->mIsPlayerTouching = false;
}

void MarinePlantNrvReaction::execute(al::NerveKeeper* a1)
{
    MarinePlant* host = (MarinePlant*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Reaction");
        if (host->mItemNum > host->mAppearedItemNum && host->mItemType == 2) {
            rp::appearOneUpPopUp(host, al::getTrans(host), host->mBaseQuat);
            host->mAppearedItemNum++;
        }
    }
    if (host->mIsPlayerTouching && (!al::isNear(host, al::getPlayerActor(), 70.0f) || al::isVelocitySlow(al::getPlayerActor(), 1.5f))) host->mIsPlayerTouching = false;
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sMarinePlantNrvWait);
}
