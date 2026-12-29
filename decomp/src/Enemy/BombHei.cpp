#include "Enemy/BombHei.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Enemy/Wanwan.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Nerve/BombHeiNrvBlowDown.hpp"
#include "Library/Nerve/BombHeiNrvChase.hpp"
#include "Library/Nerve/BombHeiNrvExplosion.hpp"
#include "Library/Nerve/BombHeiNrvFall.hpp"
#include "Library/Nerve/BombHeiNrvFindPlayer.hpp"
#include "Library/Nerve/BombHeiNrvFireBallHit.hpp"
#include "Library/Nerve/BombHeiNrvKicked.hpp"
#include "Library/Nerve/BombHeiNrvThrow.hpp"
#include "Library/Nerve/BombHeiNrvTrampleEnd.hpp"
#include "Library/Nerve/BombHeiNrvTrampleLoop.hpp"
#include "Library/Nerve/BombHeiNrvTrampleStart.hpp"
#include "Library/Nerve/BombHeiNrvWaitExplosion.hpp"
#include "Library/Nerve/BombHeiNrvWander.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void BombHeiNrvWaitExplosion::execute(al::NerveKeeper* a1)
{
    ((BombHei*)a1->mHost)->updateVelocity();
}

BombHei::BombHei(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateChase = NULL;
    mStateWander = NULL;
    mStateBlowDown = NULL;
    mWallHitTimer = 0;
    mExplosionTimer = 0;
    mExplosionTime = 0xB4;
    unk7C = 1.2f;
    mFindDistance = 600.0f;
    mIsFuseLit = false;
    mRotateSpeed = 0.0f;
}

bool BombHei::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f kickVelocity;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f upDir;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (!mFlags.mIsDead && !al::isNerve(this, &sBombHeiNrvExplosion) && !al::isNerve(this, &sBombHeiNrvFireBallHit) && !al::isNerve(this, &sBombHeiNrvBlowDown)) {
        bool isBody = al::isSensorEnemyBody(self);
        if (isBody) {
            if (al::isSensorEnemy(other) && !al::isSensorName(other, "Explode")) al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 4.5f);
            f32 upSpeed = 60.0f;
            f32 rotateSpeed = 20.0f;
            f32 x19 = 0.0f;
            if (al::isSensorName(self, "Body")) {
                if (al::isMsgPlayerFireBallAttack(msg)) {
                    al::startHitReaction(this, "\203\164\203\100\203\103\203\101\203\173\201\133\203\213" /* ファイアボール */);
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::setNerve(this, &sBombHeiNrvFireBallHit);
                    isBody = true;
                    return isBody;
                }
                if (al::isMsgPlayerInvincibleAttack(msg)) {
                    rp::startHitReactionBlowHitByMsg(msg, this, self, other);
                    mStateBlowDown->setBlowDirFromSensor(other);
                    al::setNerve(this, &sBombHeiNrvBlowDown);
                    al::startHitReactionBlowHit(this);
                    return true;
                }
                if ((al::isMsgPlayerTrample(msg) || rp::isMsgPlayerHipDropAll(msg) || al::isMsgPlayerTailAttack(msg) || al::isMsgKickKouraAttack(msg) || al::isMsgKickStoneAttack(msg) || al::isMsgPlayerBoomerangAttack(msg)) && !al::isNerve(this, &sBombHeiNrvExplosion) && !al::isNerve(this, &sBombHeiNrvThrow) && !al::isNerve(this, &sBombHeiNrvTrampleStart) && !al::isNerve(this, &sBombHeiNrvTrampleLoop) && !al::isNerve(this, &sBombHeiNrvTrampleEnd) && !al::isNerve(this, &sBombHeiNrvWaitExplosion) && !al::isNerve(this, &sBombHeiNrvKicked)) {
                    rp::startHitReactionBlowHitByMsg(msg, this, self, other);
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    sead::Vector3f* vector3f = &al::getGravity(this);
                    f32 x60 = -vector3f->y;
                    f32 x61 = -vector3f->z;
                    upDir.x = -vector3f->x;
                    upDir.y = x60;
                    upDir.z = x61;
                    if (!al::isMsgPlayerTailAttack(msg)) upSpeed = 40.0f;
                    vector2.setMul(upDir, upSpeed);
                    vector = vector2;
                    al::setVelocity(this, vector);
                    if (al::isMsgPlayerTailAttack(msg)) x19 = rotateSpeed;
                    mRotateSpeed = x19;
                    al::setNerve(this, &sBombHeiNrvTrampleStart);
                    return true;
                }
            }
            if (!al::isSensorName(self, "Kick") || (!al::isMsgPlayerKick(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) || (!al::isNerve(this, &sBombHeiNrvWaitExplosion) && !al::isNerve(this, &sBombHeiNrvKicked) && !al::isNerve(this, &sBombHeiNrvTrampleLoop) && !al::isNerve(this, &sBombHeiNrvTrampleEnd) && !al::isNerve(this, &sBombHeiNrvThrow)) || !al::isGreaterStep(this, 3)) return false;
            al::calcDirBetweenSensorsH(&kickVelocity, other, self);
            if (!al::isMsgPlayerTailAttack(msg)) x19 = 4.0f;
            kickVelocity.setMul(kickVelocity, x19);
            al::isMsgPlayerTailAttack(msg);
            kickVelocity.y = upSpeed;
            al::setVelocity(this, kickVelocity);
            vector3.setMul(*rp::getPlayerVelocity(), 0.5f);
            vector4 = vector3;
            al::addVelocity(this, vector4);
            rp::startHitReactionBlowHitByMsg(msg, this, self, other);
            al::startHitReactionBlowHit(this);
            rp::startHitReactionAttackerByMsg(msg, self, other);
            if (!al::isMsgPlayerTailAttack(msg)) rotateSpeed = 10.0f;
            mRotateSpeed = rotateSpeed;
            al::setNerve(this, &sBombHeiNrvKicked);
            return true;
        }
        return isBody;
    }
    return false;
}

void BombHei::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if ((!mFlags.mIsDead && !al::isNerve(this, &sBombHeiNrvExplosion) && !al::isNerve(this, &sBombHeiNrvFireBallHit) && !al::isNerve(this, &sBombHeiNrvBlowDown)) || al::isNerve(this, &sBombHeiNrvExplosion)) {
        if (al::isSensorName(self, "Explode") && al::isNerve(this, &sBombHeiNrvExplosion) && al::isLessEqualStep(this, 3)) {
            al::sendMsg53(other, self);
            return;
        }
        if (al::isSensorName(self, "Body")) {
            if (al::isSensorEnemy(other) && !al::isSensorName(other, "Explode")) {
                al::sendMsgPushAndKillVelocityToTarget(this, self, other);
                return;
            }
            if (al::isSensorPlayer(other)) al::sendMsg43(other, self);
        }
    }
}

// Bounces off the ground with four fifths of the speed; true as soon as it lies still.
bool BombHei::updateBound()
{
    sead::Vector3f boundVelocity;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 isStopped;
    f32 y;
    if (al::isOnGround(this, 0)) {
        if (al::isGreaterStep(this, 9) && al::isVelocitySlow(this, 4.0f)) {
            isStopped = 1;
            return isStopped;
        }
        sead::Vector3f* vector3f = &al::getVelocity(this);
        if (vector3f->y < 0.0f) {
            al::startHitReactionOnGround(this);
            sead::Vector3f* vector3f2 = &al::getVelocity(this);
            f32 x25 = vector3f2->x;
            y = vector3f2->y;
            boundVelocity.z = vector3f2->z;
            boundVelocity.x = x25;
            boundVelocity.y = y;
            boundVelocity.y = -y;
            vector.setMul(boundVelocity, 0.8f);
            vector2 = vector;
            al::setVelocity(this, vector2);
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeEmBombHeiBound1");
        }
    }
    isStopped = 0;
    return isStopped;
}

void BombHei::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::setMclAnimFrame(this, 0.0f);
    al::setMclAnimFrameRate(this, 0.0f);
    mExplosionTimer = mExplosionTime;
    mRotateSpeed = 0.0f;
    al::setNerve(this, &sBombHeiNrvWander);
    al::validateClipping(this);
}

void BombHei::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BombHei", NULL);
    initNerveStates();
    if (al::tryGetArg0(&unk7C, info)) unk7C *= 0.1f;
    al::tryGetArg1(&mExplosionTimer, info);
    al::tryGetArg2(&mFindDistance, info);
    rp::initItemCountUpCoin(this, info, 1);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void BombHei::control()
{
    if (al::isOnGround(this, 0)) {
        sead::Quatf quat;
        al::calcFloorMoveQuat(this, &quat);
        sead::Vector3f* front = al::getFrontPtr(this);
        f32 x = front->x;
        f32 y = front->y;
        f32 z = front->z;
        f32 turnedX = quat.y * z - quat.z * y + quat.w * x;
        f32 turnedW = -(quat.x * x) - quat.y * y - quat.z * z;
        f32 turnedZ = quat.x * y - quat.y * x + quat.w * z;
        f32 turnedY = quat.z * x - quat.x * z + quat.w * y;
        front->x = turnedX * quat.w - turnedY * quat.z + turnedZ * quat.y - turnedW * quat.x;
        front->y = turnedY * quat.w + turnedX * quat.z - turnedZ * quat.x - turnedW * quat.y;
        front->z = turnedY * quat.x - turnedX * quat.y + turnedZ * quat.w - turnedW * quat.z;
    }
    s32 wallHitTimer = mWallHitTimer;
    if (wallHitTimer > 0) mWallHitTimer = wallHitTimer - 1;
    if (mIsFuseLit) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvBombHeiFuse", 2);
        if (mExplosionTimer <= 0x5A) {
            al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvBombHeiBlinkFast", 2);
            if (mExplosionTimer == 0x5A) al::startMclAnim(this, "Blink");
        }
        s32 v10 = mExplosionTimer - 1;
        mExplosionTimer = v10;
        if (v10 <= 0) {
            mIsFuseLit = false;
            bool v11 = al::isNerve(this, &sBombHeiNrvExplosion);
            if (!v11 && !al::isNerve(this, &sBombHeiNrvFireBallHit)) {
                al::setNerve(this, &sBombHeiNrvExplosion);
                return;
            }
        }
    }
    bool v15 = al::isNerve(this, &sBombHeiNrvWaitExplosion);
    if (v15 || al::isNerve(this, &sBombHeiNrvKicked) || al::isNerve(this, &sBombHeiNrvTrampleStart) || al::isNerve(this, &sBombHeiNrvTrampleLoop) || al::isNerve(this, &sBombHeiNrvTrampleEnd)) {
        sead::Vector3f* vector3f2 = al::getFrontPtr(this);
        al::rotateVectorDegreeY(vector3f2, mRotateSpeed);
        f32 rotateSpeed = mRotateSpeed;
        mRotateSpeed = rotateSpeed >= 3.5f ? rotateSpeed * 0.96f : 0.0f;
    }
    rp::killByDeathAreaOrFloorCode(this);
}

void BombHeiNrvThrow::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f wallVelocity;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mIsFuseLit = true;
        al::tryStartAction(host, "TrampleLoop");
        if (host->mExplosionTimer < 0x5A) al::startMclAnim(host, "Blink");
    }
    if (al::isCollidedWall(host) && host->mWallHitTimer == 0) {
        host->mWallHitTimer = 0xA;
        sead::Vector3f* vector3f = al::getCollidedWallNormal(host);
        sead::Vector3f* vector3f2 = &al::getVelocity(host);
        if (vector3f->x * vector3f2->x + vector3f->y * vector3f2->y + vector3f->z * vector3f2->z < 0.0f) {
            sead::Vector3f* vector3f3 = &al::getVelocity(host);
            f32 x23 = vector3f3->x;
            y = vector3f3->y;
            wallVelocity.z = vector3f3->z;
            wallVelocity.x = x23;
            wallVelocity.y = y;
            al::parallelizeVec(&wallVelocity, *al::getCollidedWallNormal(host), wallVelocity);
            sead::Vector3f* vector3f4 = &al::getVelocity(host);
            vector.setMul(wallVelocity, 1.16f);
            vector3 = vector;
            vector4.setSub(*vector3f4, vector3);
            vector2 = vector4;
            al::setVelocity(host, vector2);
        }
    }
    host->updateVelocity();
    if (al::isOnGround(host, 0) && !al::isSklAnimPlaying(host, "ThrowLand", 0)) al::tryStartAction(host, "ThrowLand");
    if (host->updateBound()) {
        al::setVelocityZero(host);
        al::invalidateClipping(host);
        al::setNerve(host, &sBombHeiNrvWaitExplosion);
        return;
    }
    if (!al::isGreaterStep(host, 0x96)) return;
    host->kill();
}

void BombHeiNrvWander::execute(al::NerveKeeper* a1)
{
    ((BombHei*)a1->mHost)->exeWander();
}

void BombHei::initNerveStates()
{
    BombHeiNrvWander* bombHeiNrvWander;
    if (al::isOnGround(this, 0)) {
        bombHeiNrvWander = &sBombHeiNrvWander;
    } else {
        bombHeiNrvWander = (BombHeiNrvWander*)&sBombHeiNrvFall;
    }
    al::initNerve(this, bombHeiNrvWander, 3);
    void* p = operator new(32);
    void* p2 = p;
    if (p2) {
        new (p2) WalkerStateWander(this, al::getFrontPtr(this), &sBombHeiWalkerStateParam, &sBombHeiWalkerStateWanderParam);
        p = p2;
    }
    mStateWander = (WalkerStateWander*)p;
    void* p3 = operator new(0x24);
    void* p4 = p3;
    if (p4) {
        new (p4) WalkerStateChase(this, al::getFrontPtr(this), &sBombHeiWalkerStateParam, &sBombHeiWalkerStateChaseParam, false);
        p3 = p4;
    }
    mStateChase = (WalkerStateChase*)p3;
    mStateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    al::initNerveState(this, mStateWander, &sBombHeiNrvWander, "state:Wander");
    al::initNerveState(this, mStateChase, &sBombHeiNrvChase, "state:Chase");
    al::initNerveState(this, mStateBlowDown, &sBombHeiNrvBlowDown, "state:BlowDown");
}

void al::CollisionParts::calcMoveQuat(sead::Quatf* outQuat)
{
    sead::Quatf quatf2;
    sead::Quatf quatf;
    makeQuat(&quatf2, &mPrevBaseInvMtx);
    makeQuat(&quatf, &mBaseMtx);
    multiplyQuat(outQuat, &quatf2, &quatf);
}

// How the floor below the actor has turned since the last frame.
void al::calcFloorMoveQuat(al::LiveActor* actor, sead::Quatf* outQuat)
{
    actor->mCollider->mFloorHitInfo.mTriangle.mCollisionParts->calcMoveQuat(outQuat);
}

void BombHeiNrvFindPlayer::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Find");
        host->mIsFuseLit = true;
        al::invalidateClipping(host);
        al::setVelocityZero(host);
    }
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x14)) return;
    al::setNerve(host, &sBombHeiNrvChase);
}

void BombHeiNrvChase::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::updateNerveState(host) || al::isOnGround(host, 3)) return;
    al::setNerve(host, &sBombHeiNrvFall);
}

void BombHeiNrvExplosion::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Explosion");
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void BombHeiNrvBlowDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    BombHei* host = (BombHei*)a1->mHost;
    if (al::updateNerveState(host)) {
        vector.setAdd(al::getTrans(host), sBombHeiCoinOffset);
        vector2 = vector;
        rp::appearCountUpCoin(host, vector2);
        host->kill();
    }
}

void BombHeiNrvKicked::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) al::invalidateClipping(host);
    host->updateVelocity();
    if (al::isOnGround(host, 0)) {
        if (!al::isSklAnimPlaying(host, "TrampleEnd", 0)) {
            al::tryStartAction(host, "TrampleEnd");
            al::setSklAnimFrame(host, 0, al::getSklAnimFrameMax(host, 0));
        }
        if (host->updateBound()) {
            al::setVelocityZero(host);
            al::setNerve(host, &sBombHeiNrvWaitExplosion);
        }
    }
}

void BombHeiNrvTrampleEnd::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "TrampleEnd");
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::invalidateClipping(host);
    al::setNerve(host, &sBombHeiNrvWaitExplosion);
}

void BombHeiNrvFireBallHit::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mIsFuseLit = true;
        al::startMclAnim(host, "Blink");
        al::invalidateClipping(host);
        al::tryStartAction(host, "FireBallHit");
        al::setVelocityZero(host);
        al::addVelocityAgainstGravity(host, 60.0f);
    }
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0xB)) return;
    al::setNerve(host, &sBombHeiNrvExplosion);
}

void BombHeiNrvTrampleLoop::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "TrampleLoop");
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x1E) && !al::isOnGround(host, 0)) return;
    al::setNerve(host, &sBombHeiNrvTrampleEnd);
}

void BombHeiNrvTrampleStart::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mIsFuseLit = true;
        al::tryStartAction(host, "TrampleStart");
    }
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBombHeiNrvTrampleLoop);
}
