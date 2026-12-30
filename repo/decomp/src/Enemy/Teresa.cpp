#include "Enemy/TeresaParts.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Teresa.hpp"
#include "Enemy/TeresaType.hpp"
#include "Enemy/TeresaWander.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaObjEdgePos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/TeresaNrvAppear.hpp"
#include "Library/Nerve/TeresaNrvAttackSuccess.hpp"
#include "Library/Nerve/TeresaNrvAttackTail.hpp"
#include "Library/Nerve/TeresaNrvChase.hpp"
#include "Library/Nerve/TeresaNrvChaseEnd.hpp"
#include "Library/Nerve/TeresaNrvDie.hpp"
#include "Library/Nerve/TeresaNrvFind.hpp"
#include "Library/Nerve/TeresaNrvReaction.hpp"
#include "Library/Nerve/TeresaNrvReactionAppear.hpp"
#include "Library/Nerve/TeresaNrvReturnToArea.hpp"
#include "Library/Nerve/TeresaNrvShyEndWait.hpp"
#include "Library/Nerve/TeresaNrvShyStart.hpp"
#include "Library/Nerve/TeresaNrvShyWait.hpp"
#include "Library/Nerve/TeresaNrvTurn.hpp"
#include "Library/Nerve/TeresaNrvWait.hpp"
#include "Library/Nerve/TeresaNrvWander.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

f32 al::calcNerveEaseInRate(al::IUseNerve* user, s32 startStep, s32 endStep)
{
    return al::easeIn(al::calcNerveRate(user, startStep, endStep));
}

// Heads for the nearest edge of the area if the next step would leave the areas.
bool Teresa::tryStayInArea(al::AreaObj* area)
{
    sead::Vector3f newVelocity;
    sead::Vector3f vector;
    sead::Vector3f nextTrans;
    sead::Vector3f toEdge;
    if (area) {
        sead::Vector3f* vector3f = &al::getVelocity(this);
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        f32 z = vector3f->z;
        f32 speed = __builtin_sqrtf(x5 * x5 + y * y + z * z);
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        vector.setAdd(*vector3f2, al::getVelocity(this));
        nextTrans = vector;
        if (!al::isInAreaObj(mAreaGroup, nextTrans)) {
            al::calcNearestAreaObjEdgePos(&mAreaEdgePos, area, nextTrans);
            toEdge.setSub(mAreaEdgePos, al::getTrans(this));
            f32 x27 = toEdge.x;
            f32 z2 = toEdge.z;
            newVelocity.x = x27;
            newVelocity.y = 0.0f;
            newVelocity.z = z2;
            if (__builtin_sqrtf(x27 * x27 + 0.0f * 0.0f + z2 * z2) > speed) al::setVecLength(&newVelocity, speed);
            al::setVelocity(this, newVelocity);
            return true;
        }
    }
    return false;
}

// With areas of its own, it only finds a player who is in one of them.
bool Teresa::isFindPlayer()
{
    bool isFind;
    if (rp::isPlayerStatueOnGround()) {
        isFind = false;
    } else {
        if (al::isNear(this, al::getPlayerActor(), 2000.0f) && mAreaGroup) {
            sead::Vector3f* vector3f = &rp::getPlayerPos();
            isFind = al::isInAreaObj(mAreaGroup, *vector3f);
            if (!isFind) return isFind;
        }
        isFind = true;
    }
    return isFind;
}

void Teresa::updateVelocity()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x16;
    vector.setMul(al::getGravity(this), 0.0f);
    vector2 = vector;
    al::addVelocity(this, vector2);
    if (al::isNerve(this, &sTeresaNrvWait)) {
        x16 = 0.92f;
    } else {
        x16 = 0.99998f;
    }
    al::scaleVelocity(this, x16);
}

Teresa::Teresa(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mAreaGroup = NULL;
    mArea = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mAreaTrans.x = sead::Vector3f::zero.x;
    mAreaTrans.y = y;
    mAreaTrans.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mAreaEdgePos.x = sead::Vector3f::zero.x;
    mAreaEdgePos.y = y2;
    mAreaEdgePos.z = z2;
    mInitTrans = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mCoinNum = 0;
    mPlayerTrans.z = z3;
    mType = cTeresaType_Teresa;
    mEnemyCounter = NULL;
    mReactionTimer = 0;
    mMoveType = 0;
    mPlayerTrans.x = x5;
    mPlayerTrans.y = y3;
}

void rp::appearCountUpCoinThreeAbove(al::LiveActor* actor)
{
    rp::appearCountUpCoinThreeAbove(actor, al::getTrans(actor));
}

bool Teresa::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isNerve(this, &sTeresaNrvDie)) {
        TeresaType type = mType;
        if ((type != cTeresaType_Teresa && type != cTeresaType_TeresaTail) || !al::isNerve(this, &sTeresaNrvReaction)) {
            bool v3 = al::isSensorName(self, "TeresaBody");
            if (v3) {
                if (al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 0.05f)) {
                    v3 = true;
                } else {
                    if (!al::isMsgPlayerInvincibleAttack(msg)) {
                        if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsg9(msg)) return false;
                        if (mReactionTimer == 0) {
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            mReactionTimer = 5;
                        }
                        if (al::isNerve(this, &sTeresaNrvReaction)) return false;
                        al::setNerve(this, &sTeresaNrvReaction);
                        return false;
                    }
                    al::startHitReactionDeath(this);
                    al::setNerve(this, &sTeresaNrvDie);
                    v3 = true;
                }
            }
            return v3;
        }
    }
    return false;
}

void Teresa::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sTeresaNrvDie) && !al::isNerve(this, &sTeresaNrvReaction)) {
        if (al::isSensorEnemy(other) && al::isSensorName(self, "TeresaBody") && al::isSensorName(other, "TeresaBody")) {
            al::sendMsgPushAndKillVelocityToTarget(this, self, other);
            return;
        }
        if ((al::isSensorName(self, "Attack") || al::isSensorName(self, "Tail")) && al::isSensorPlayer(other) && !al::isNerve(this, &sTeresaNrvAttackSuccess) && al::sendMsgEnemyAttack(other, self)) {
            if (al::isSensorName(self, "Attack")) {
                al::setNerve(this, &sTeresaNrvAttackSuccess);
                return;
            }
            if (al::isSensorName(self, "Tail")) al::setNerve(this, &sTeresaNrvAttackTail);
        }
    }
}

void Teresa::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    objectName = NULL;
    if (!al::tryGetObjectName(&objectName, info)) {
        al::LiveActor::kill();
    } else {
        al::tryGetArg0(&mMoveType, info);
        al::initActorWithArchiveName(this, info, objectName, NULL);
        if (al::isObjectName(info, "TeresaBig")) {
            mCoinNum = 3;
        } else {
            mCoinNum = 1;
        }
        rp::initItemCoin(this, info, mCoinNum);
        if (al::isObjectName(info, "Teresa")) mType = cTeresaType_Teresa;
        if (al::isObjectName(info, "TeresaBig")) mType = cTeresaType_TeresaBig;
        if (al::isObjectName(info, "TeresaTail")) mType = cTeresaType_TeresaTail;
        if (al::isObjectName(info, "TeresaTail") && mEnemyCounter) rp::initItemSuperLeaf(this, info);
        al::initNerve(this, &sTeresaNrvWait, 0);
        sead::Vector3f* vector3f = &al::getTrans(this);
        mInitTrans.x = vector3f->x;
        mInitTrans.y = vector3f->y;
        mInitTrans.z = vector3f->z;
        mAreaTrans = mInitTrans;
        al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
        if (al::trySyncStageSwitchAppear(this)) makeActorDead();
        al::AreaObjGroup* areaGroup = mAreaGroup;
        if (!areaGroup) {
            areaGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
            mAreaGroup = areaGroup;
            if (!areaGroup) return;
        }
        if (areaGroup->mAreaObjNum > 0) mArea = areaGroup->getAreaObj(0);
    }
}

// The last one of an EnemyCounter's group leaves a Super Leaf.
void Teresa::kill()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::LiveActor::kill();
    if (mType == cTeresaType_TeresaTail) {
        EnemyCounter* enemyCounter = mEnemyCounter;
        if (enemyCounter && enemyCounter->mIsItemMemberNext) {
            sead::Quatf* quatf = &al::getQuat(this);
            rp::appearItemSuperLeaf(this, al::getTrans(this), *quatf);
            al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
            return;
        }
    }
    if (mCoinNum != 1) {
        rp::appearCountUpCoinThreeAbove(this);
        return;
    }
    vector.setAdd(al::getTrans(this), sTeresaTailCoinOffset);
    vector2 = vector;
    rp::appearCountUpCoin(this, vector2);
}

void Teresa::appear()
{
    al::tryStartAction(this, "Appear");
    makeActorAppeared();
    al::setNerve(this, &sTeresaNrvAppear);
}

void Teresa::control()
{
    s32 reactionTimer = mReactionTimer;
    if (reactionTimer > 0) mReactionTimer = reactionTimer - 1;
}

void TeresaNrvChaseEnd::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    sead::Vector3f frontDir;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    al::calcFrontDirByQuat(&frontDir, host);
    sead::Vector3f* vector3f = &al::getVelocity(host);
    f32 frontSpeed = frontDir.x * vector3f->x + frontDir.y * vector3f->y + frontDir.z * vector3f->z;
    vector.setMul(frontDir, frontSpeed - frontSpeed * 0.05f);
    vector2 = vector;
    al::setVelocity(host, vector2);
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x1E)) {
        if (!rp::isPlayerStatueOnGround()) {
            rp::calcPlayerFrontDir(&playerFrontDir);
            sead::Vector3f* vector3f2 = &al::getTrans(host);
            if (al::isInSightFan(al::getPlayerActor(), *vector3f2, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
                al::setNerve(host, &sTeresaNrvShyStart);
                return;
            }
        }
        if (host->isFindPlayer()) al::setNerve(host, &sTeresaNrvChase);
    } else {
        al::setNerve(host, &sTeresaNrvTurn);
    }
}

void TeresaNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    sead::Vector3f vector2;
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    f32 turnRate;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host) && !al::isSklAnimPlaying(host, "Wait", 0)) al::tryStartAction(host, "Wait");
    al::calcFrontDirByQuat(&frontDir, host);
    sead::Vector3f* vector3f = &al::getVelocity(host);
    f32 x21 = vector3f->x;
    f32 y = vector3f->y;
    f32 z = vector3f->z;
    f32 speed = __builtin_sqrtf(x21 * x21 + y * y + z * z);
    vector.setMul(frontDir, speed - speed * 0.1f);
    vector2 = vector;
    al::setVelocity(host, vector2);
    sead::Vector3f* vector3f2 = &al::getTrans(host);
    al::AreaObj* areaObj = al::tryFindAreaObj(host->mAreaGroup, *vector3f2);
    if (areaObj) {
        host->mArea = areaObj;
        al::tryGetTrans(&host->mAreaTrans, *areaObj->mPlacementInfo);
    }
    host->updateVelocity();
    host->tryStayInArea(host->mArea);
    if (!al::isLessStep(host, 0x14)) {
        turnRate = 1.0f - al::calcNerveEaseInRate(host, 0x14, 0x32);
    } else {
        turnRate = al::calcNerveEaseInRate(host, 0, 0x14);
    }
    al::rotateQuatYDirDegree(host, (1.0f - turnRate) * 0.5f + turnRate * 6.0f);
    if (!rp::isPlayerStatueOnGround()) {
        rp::calcPlayerFrontDir(&playerFrontDir);
        sead::Vector3f* vector3f3 = &al::getTrans(host);
        if (al::isInSightFan(al::getPlayerActor(), *vector3f3, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
            al::setNerve(host, &sTeresaNrvShyStart);
            return;
        }
    }
    if (host->isFindPlayer()) {
        al::setNerve(host, &sTeresaNrvFind);
        return;
    }
    if (al::isGreaterStep(host, 0x3C)) al::setNerve(host, &sTeresaNrvWait);
}

void Teresa::setEnemyCounter(EnemyCounter* counter)
{
    mEnemyCounter = counter;
}

void TeresaNrvChase::execute(al::NerveKeeper* a1)
{
    ((Teresa*)a1->mHost)->exeChase();
}

void TeresaNrvReturnToArea::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f upDir;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f frontDir;
    Teresa* host = (Teresa*)a1->mHost;
    sead::Vector3f* vector3f = &al::getTrans(host);
    al::AreaObj* areaObj = al::tryFindAreaObj(host->mAreaGroup, *vector3f);
    if (areaObj) {
        host->mArea = areaObj;
        al::tryGetTrans(&host->mAreaTrans, *areaObj->mPlacementInfo);
    }
    al::turnToTarget(host, host->mAreaTrans, al::calcNerveEaseInRate(host, 0xB4) * 1.5f);
    al::calcFrontDirByQuat(&frontDir, host);
    sead::Vector3f* vector3f2 = &al::getVelocity(host);
    f32 x20 = vector3f2->x;
    f32 y = vector3f2->y;
    f32 z = vector3f2->z;
    f32 speed = __builtin_sqrtf(x20 * x20 + y * y + z * z);
    vector.setMul(frontDir, speed + (10.0f - speed) * 0.08f);
    vector2 = vector;
    al::setVelocity(host, vector2);
    al::calcUpDirByQuat(&upDir, host);
    sead::Vector3f* vector3f3 = &al::getTrans(host);
    vector5.setMul(upDir, host->mInitTrans.y - vector3f3->y);
    vector4 = vector5;
    vector6.setMul(vector4, 0.005f);
    vector3 = vector6;
    al::addVelocity(host, vector3);
    host->updateVelocity();
    if (!al::isNear(host, host->mAreaTrans, 600.0f)) {
        if (!rp::isPlayerStatueOnGround()) {
            rp::calcPlayerFrontDir(&playerFrontDir);
            sead::Vector3f* vector3f4 = &al::getTrans(host);
            if (al::isInSightFan(al::getPlayerActor(), *vector3f4, playerFrontDir, 2000.0f, 60.0f, 180.0f)) al::setNerve(host, &sTeresaNrvShyStart);
        }
    } else {
        al::setNerve(host, &sTeresaNrvWait);
    }
}

void TeresaNrvWander::execute(al::NerveKeeper* a1)
{
    ((Teresa*)a1->mHost)->exeWander();
}

void TeresaNrvDie::execute(al::NerveKeeper* a1)
{
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Die");
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void TeresaNrvFind::execute(al::NerveKeeper* a1)
{
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Find");
    al::turnToTarget(host, host->mPlayerTrans, 4.0f);
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTeresaNrvChase);
}

void TeresaNrvShyEndWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ShyEndWait");
    host->updateVelocity();
    if (!al::isGreaterStep(host, 8)) return;
    if (!rp::isPlayerStatueOnGround()) {
        rp::calcPlayerFrontDir(&playerFrontDir);
        sead::Vector3f* vector3f = &al::getTrans(host);
        if (al::isInSightFan(al::getPlayerActor(), *vector3f, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
            al::setNerve(host, &sTeresaNrvShyWait);
            return;
        }
    }
    if (!host->isFindPlayer()) {
        al::setNerve(host, &sTeresaNrvChaseEnd);
        return;
    }
    al::setNerve(host, &sTeresaNrvChase);
}

void TeresaNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isGreaterStep(host, 0x14)) {
        if (!rp::isPlayerStatueOnGround()) {
            rp::calcPlayerFrontDir(&playerFrontDir);
            sead::Vector3f* vector3f = &al::getTrans(host);
            if (al::isInSightFan(al::getPlayerActor(), *vector3f, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
                al::setNerve(host, &sTeresaNrvShyStart);
                return;
            }
        }
        if (host->isFindPlayer()) {
            al::setNerve(host, &sTeresaNrvChase);
            return;
        }
    }
    if (al::isFirstStep(host) && !al::isSklAnimPlaying(host, "Wait", 0)) al::tryStartAction(host, "Wait");
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x19)) return;
    if (host->mMoveType == 0) {
        al::setNerve(host, &sTeresaNrvWander);
        return;
    }
    al::setNerve(host, &sTeresaNrvReturnToArea);
}

void TeresaNrvAppear::execute(al::NerveKeeper* a1)
{
    Teresa* host = (Teresa*)a1->mHost;
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTeresaNrvChase);
}

void TeresaNrvAttackSuccess::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "AttackSuccess");
    }
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    if (!rp::isPlayerStatueOnGround()) {
        rp::calcPlayerFrontDir(&playerFrontDir);
        sead::Vector3f* vector3f = &al::getTrans(host);
        if (al::isInSightFan(al::getPlayerActor(), *vector3f, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
            al::setNerve(host, &sTeresaNrvShyStart);
            return;
        }
    }
    if (!host->isFindPlayer()) {
        al::setNerve(host, &sTeresaNrvChaseEnd);
        return;
    }
    al::setNerve(host, &sTeresaNrvChase);
}

void TeresaNrvShyWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::scaleVelocity(host, 0.0f);
        if (!al::isSklAnimPlaying(host, "ShyWait", 0)) al::tryStartAction(host, "ShyWait");
    }
    host->updateVelocity();
    al::turnToTarget(host, host->mPlayerTrans, 50.0f);
    if (!rp::isPlayerStatueOnGround()) {
        rp::calcPlayerFrontDir(&playerFrontDir);
        sead::Vector3f* vector3f = &al::getTrans(host);
        if (al::isInSightFan(al::getPlayerActor(), *vector3f, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
            al::setNerve(host, &sTeresaNrvShyWait);
            return;
        }
    }
    if (!al::isGreaterStep(host, 5)) return;
    al::setNerve(host, &sTeresaNrvShyEndWait);
}

void TeresaNrvReaction::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "Reaction");
    }
    if (!al::isActionEnd(host)) return;
    if (host->mType != cTeresaType_TeresaBig) {
        al::setNerve(host, &sTeresaNrvReactionAppear);
        return;
    }
    if (!rp::isPlayerStatueOnGround()) {
        rp::calcPlayerFrontDir(&playerFrontDir);
        sead::Vector3f* vector3f = &al::getTrans(host);
        if (al::isInSightFan(al::getPlayerActor(), *vector3f, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
            al::setNerve(host, &sTeresaNrvShyStart);
            return;
        }
    }
    if (!host->isFindPlayer()) {
        al::setNerve(host, &sTeresaNrvWait);
        return;
    }
    al::setNerve(host, &sTeresaNrvChase);
}

void TeresaNrvShyStart::execute(al::NerveKeeper* a1)
{
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "ShyStart");
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        host->mPlayerTrans.x = vector3f->x;
        host->mPlayerTrans.y = vector3f->y;
        host->mPlayerTrans.z = vector3f->z;
    }
    host->updateVelocity();
    al::turnToTarget(host, host->mPlayerTrans, 50.0f);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sTeresaNrvShyWait);
}

void TeresaNrvAttackTail::execute(al::NerveKeeper* a1)
{
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) al::setVelocityZero(host);
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sTeresaNrvWait);
}

void TeresaNrvReactionAppear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerFrontDir;
    Teresa* host = (Teresa*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ReactionAppear");
    if (!al::isActionEnd(host)) return;
    if (!rp::isPlayerStatueOnGround()) {
        rp::calcPlayerFrontDir(&playerFrontDir);
        sead::Vector3f* vector3f = &al::getTrans(host);
        if (al::isInSightFan(al::getPlayerActor(), *vector3f, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
            al::setNerve(host, &sTeresaNrvShyStart);
            return;
        }
    }
    if (!host->isFindPlayer()) {
        al::setNerve(host, &sTeresaNrvWait);
        return;
    }
    al::setNerve(host, &sTeresaNrvChase);
}
