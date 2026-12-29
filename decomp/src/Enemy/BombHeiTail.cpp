#include "Enemy/BombHeiTailParts.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/BombHeiTail.hpp"
#include "Enemy/BombHeiTailGenerator.hpp"
#include "Enemy/BombHeiTailUpdateVelocity.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Nerve/BombHeiTailGeneratorNrvGenerate.hpp"
#include "Library/Nerve/BombHeiTailGeneratorNrvWait.hpp"
#include "Library/Nerve/BombHeiTailNrvBlowDown.hpp"
#include "Library/Nerve/BombHeiTailNrvExplosion.hpp"
#include "Library/Nerve/BombHeiTailNrvFall.hpp"
#include "Library/Nerve/BombHeiTailNrvFireBallHit.hpp"
#include "Library/Nerve/BombHeiTailNrvLand.hpp"
#include "Library/Nerve/BombHeiTailNrvLaunchFall.hpp"
#include "Library/Nerve/BombHeiTailNrvRailFall.hpp"
#include "Library/Nerve/BombHeiTailNrvReaction.hpp"
#include "Library/Nerve/BombHeiTailNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool BombHeiTail::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sBombHeiTailNrvExplosion) && !al::isNerve(this, &sBombHeiTailNrvFireBallHit) && !al::isNerve(this, &sBombHeiTailNrvBlowDown)) {
        bool v4 = al::isSensorEnemyBody(self);
        if (v4) {
            if (!al::isSensorEnemy(other) || al::isSensorName(other, "Explode") || !al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 4.5f) || (!al::isNerve(this, &sBombHeiTailNrvLaunchFall) && !al::isNerve(this, &sBombHeiTailNrvRailFall))) {
                if (al::isSensorName(self, "Body")) {
                    if (al::isMsgPlayerFireBallAttack(msg)) {
                        al::startHitReaction(this, "\203\164\203\100\203\103\203\101\203\173\201\133\203\213" /* ファイアボール */);
                        rp::startHitReactionAttackerByMsg(msg, self, other);
                        al::setNerve(this, &sBombHeiTailNrvFireBallHit);
                        return true;
                    }
                    if (al::isMsgPlayerInvincibleAttack(msg) && !al::isNerve(this, &sBombHeiTailNrvBlowDown)) {
                        rp::startHitReactionBlowHitByMsg(msg, this, self, other);
                        mStateBlowDown->setBlowDirFromSensor(other);
                        al::setNerve(this, &sBombHeiTailNrvBlowDown);
                        return true;
                    }
                }
                if (!al::isSensorName(self, "Kick") || (!al::isMsgPlayerKick(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg))) return false;
                return receiveMsgKick(msg, other, self);
            }
            al::setNerve(this, &sBombHeiTailNrvFall);
            v4 = true;
        }
        return v4;
    }
    return false;
}

void BombHeiTailNrvReaction::execute(al::NerveKeeper* a1)
{
    ((BombHeiTail*)a1->mHost)->exeReaction();
}

void BombHeiTailNrvRailFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f moveDir;
    sead::Vector3f frontDir;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x17;
    f32 y;
    f32 z;
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Fall");
        al::setVelocityZero(host);
    }
    al::moveSyncRail(host, host->mMoveSpeed);
    if (!al::isLoopRail(host)) {
        sead::Vector3f* vector3f = &al::getRailDir(host);
        x17 = -vector3f->x;
        y = -vector3f->y;
        z = -vector3f->z;
    } else {
        sead::Vector3f* vector3f2 = &al::getRailDir(host);
        x17 = vector3f2->x;
        y = vector3f2->y;
        z = vector3f2->z;
    }
    moveDir.x = x17;
    moveDir.y = y;
    moveDir.z = z;
    frontDir.x = x17;
    frontDir.y = y;
    frontDir.z = z;
    frontDir.y = 0.0f;
    al::normalizeOrZero(&frontDir);
    al::turnFrontToDirDegreeH(host, al::getFrontPtr(host), frontDir, 4.0f);
    if (!al::isOnGround(host, 0) || !al::isGreaterEqualStep(host, 5)) {
        if (al::isRailReachedEdge(host)) {
            vector.setMul(moveDir, host->mMoveSpeed);
            vector3 = vector;
            vector4.setMul(vector3, 1.0f);
            vector2 = vector4;
            al::addVelocity(host, vector2);
            al::setNerve(host, &sBombHeiTailNrvFall);
        }
    } else {
        vector7.setMul(moveDir, host->mMoveSpeed);
        vector6 = vector7;
        vector8.setMul(vector6, 1.0f);
        vector5 = vector8;
        al::addVelocity(host, vector5);
        al::setNerve(host, &sBombHeiTailNrvLand);
    }
}

bool BombHeiTail::receiveMsgKick(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f velocity;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    bool isReceived;
    f32 speed;
    f32 rotateSpeed;
    if (((!al::isNerve(this, &sBombHeiTailNrvLand) && !al::isNerve(this, &sBombHeiTailNrvWait) && !al::isNerve(this, &sBombHeiTailNrvReaction)) || !al::isGreaterStep(this, 3)) && !al::isNerve(this, &sBombHeiTailNrvRailFall)) {
        isReceived = al::isNerve(this, &sBombHeiTailNrvLaunchFall);
        if (!isReceived) return isReceived;
    }
    al::calcDirBetweenSensorsH(&velocity, other, self);
    if (al::isMsgPlayerTailAttack(msg)) {
        speed = 0.0f;
    } else {
        speed = 4.0f;
    }
    velocity.setMul(velocity, speed);
    al::isMsgPlayerTailAttack(msg);
    velocity.y = 60.0f;
    al::setVelocity(this, velocity);
    vector.setMul(*rp::getPlayerVelocity(), 0.5f);
    vector2 = vector;
    al::addVelocity(this, vector2);
    rp::startHitReactionBlowHitByMsg(msg, this, self, other);
    al::startHitReaction(this, "\203\114\203\142\203\116" /* キック */);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    if (al::isMsgPlayerTailAttack(msg)) {
        rotateSpeed = 30.0f;
    } else {
        rotateSpeed = 10.0f;
    }
    mRotateSpeed = rotateSpeed;
    if ((!al::isNerve(this, &sBombHeiTailNrvLand) && !al::isNerve(this, &sBombHeiTailNrvWait) && !al::isNerve(this, &sBombHeiTailNrvReaction)) || !al::isGreaterStep(this, 3)) {
        if (!al::isNerve(this, &sBombHeiTailNrvRailFall)) {
            isReceived = al::isNerve(this, &sBombHeiTailNrvLaunchFall);
            if (!isReceived) return isReceived;
        }
        al::setNerve(this, &sBombHeiTailNrvFall);
        return true;
    }
    al::setNerve(this, &sBombHeiTailNrvReaction);
    isReceived = true;
    return isReceived;
}

void BombHeiTail::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if ((!mFlags.mIsDead && !al::isNerve(this, &sBombHeiTailNrvExplosion) && !al::isNerve(this, &sBombHeiTailNrvFireBallHit) && !al::isNerve(this, &sBombHeiTailNrvBlowDown)) || al::isNerve(this, &sBombHeiTailNrvExplosion)) {
        if (al::isSensorName(self, "Explode") && al::isNerve(this, &sBombHeiTailNrvExplosion)) {
            al::sendMsg53(other, self);
            return;
        }
        if (al::isSensorName(self, "Body")) {
            if (al::isSensorEnemy(other) && !al::isSensorName(other, "Explode")) {
                al::sendMsgPushAndKillVelocityToTarget(this, self, other);
                return;
            }
            if (al::isSensorPlayer(other)) al::sendMsg41(other, self);
        }
    }
}

void BombHeiTailNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Quatf floorRotate;
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    host->updateVelocity();
    if (al::isOnGround(host, 0)) {
        al::calcFloorMoveQuat(host, &floorRotate);
        sead::Vector3f* vector3f = al::getFrontPtr(host);
        f32 z = vector3f->z;
        f32 y = floorRotate.y;
        f32 x17 = vector3f->x;
        f32 x18 = floorRotate.x;
        f32 y2 = vector3f->y;
        f32 z2 = floorRotate.z;
        f32 w = floorRotate.w;
        f32 x19 = y * z - z2 * y2 + w * x17;
        f32 x20 = -(x18 * x17) - y * y2 - z2 * z;
        f32 x21 = x18 * y2 - y * x17 + w * z;
        f32 x22 = z2 * x17 - x18 * z + w * y2;
        vector3f->x = x19 * w - x22 * z2 + x21 * y - x20 * x18;
        vector3f->y = x22 * floorRotate.w + x19 * floorRotate.z - x21 * floorRotate.x - x20 * floorRotate.y;
        vector3f->z = x22 * floorRotate.x - x19 * floorRotate.y + x21 * floorRotate.w - x20 * floorRotate.z;
    }
}

void BombHeiTail::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BombHeiTail", NULL);
    al::initNerve(this, &sBombHeiTailNrvFall, 1);
    al::tryGetArg0(&mMoveSpeed, info);
    EnemyStateBlowDown* p = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sBombHeiTailNrvBlowDown, "state:BlowDown");
    al::onDrawClipping(this);
    if (mGenerator) {
        makeActorDead();
        return;
    }
    rp::initItemCountUpCoin(this, info, 1);
    initRailKeeper(info);
    al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void BombHeiTail::appear()
{
    al::LiveActor::appear();
    al::setMclAnimFrame(this, 0.0f);
    al::setMclAnimFrameRate(this, 0.0f);
    mTimer = mLifeTime;
    mRotateSpeed = 0.0f;
    al::resetPosition(this);
    if (mTimer <= 0x5A) al::startMclAnim(this, "Blink");
    if (mGenerator) return;
    al::setNerve(this, &sBombHeiTailNrvRailFall);
    al::setSyncRailToStart(this);
}

void BombHeiTail::control()
{
    f32 brakeRate;
    al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvBombHeiFuse", 2);
    if (mTimer <= 0x5A) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvBombHeiBlinkFast", 2);
        if (mTimer == 0x5A) al::startMclAnim(this, "Blink");
    }
    s32 timer = mTimer - 1;
    mTimer = timer;
    if (timer <= 0 && !al::isNerve(this, &sBombHeiTailNrvExplosion) && !al::isNerve(this, &sBombHeiTailNrvFireBallHit)) {
        al::setNerve(this, &sBombHeiTailNrvExplosion);
        return;
    }
    sead::Vector3f* vector3f = al::getFrontPtr(this);
    al::rotateVectorDegreeY(vector3f, mRotateSpeed);
    f32 rotateSpeed = mRotateSpeed;
    if (rotateSpeed >= 3.5f) brakeRate = 0.96f;
    mRotateSpeed = rotateSpeed < 3.5f ? 0.0f : rotateSpeed * brakeRate;
    rp::killByDeathAreaOrFloorCode(this);
}

BombHeiTail::BombHeiTail(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mStateBlowDown = NULL;
    mTimer = 0;
    mLifeTime = 0xF0;
    mRotateSpeed = 0.0f;
    mMoveSpeed = 10.0f;
    mGenerator = NULL;
    mLaunchTarget = *&sead::Vector3f::zero;
}

void BombHeiTailGenerator::appearCoin(al::LiveActor* bomb)
{
    if (mCoinNum < 3) {
        rp::appearCountUpCoin(this, al::getTrans(bomb));
        mCoinNum++;
    }
}

void BombHeiTailGenerator::onSwitchOff()
{
    al::setNerve(this, &sBombHeiTailGeneratorNrvWait);
}

void BombHeiTailGenerator::onSwitchOn()
{
    if (al::isNerve(this, &sBombHeiTailGeneratorNrvGenerate)) return;
    al::setNerve(this, &sBombHeiTailGeneratorNrvGenerate);
}

void BombHeiTailGeneratorNrvGenerate::execute(al::NerveKeeper* a1)
{
    ((BombHeiTailGenerator*)a1->mHost)->exeGenerate();
}

void BombHeiTailNrvFall::execute(al::NerveKeeper* a1)
{
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    host->updateVelocity();
    if (!al::isOnGround(host, 0) || !al::isGreaterEqualStep(host, 5)) return;
    al::setNerve(host, &sBombHeiTailNrvLand);
}

void BombHeiTailNrvLand::execute(al::NerveKeeper* a1)
{
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    host->updateVelocity();
    if (!al::isActionEnd(host) || !al::isVelocitySlow(host, 5.0f)) return;
    al::setVelocityZero(host);
    al::setNerve(host, &sBombHeiTailNrvWait);
}

void BombHeiTailNrvExplosion::execute(al::NerveKeeper* a1)
{
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Explosion");
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void BombHeiTailNrvBlowDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    BombHeiTailGenerator* generator = host->mGenerator;
    if (!generator) {
        vector.setAdd(al::getTrans(host), sBombHeiTailCoinOffset);
        vector2 = vector;
        rp::appearCountUpCoin(host, vector2);
    } else {
        generator->appearCoin(host);
    }
    host->kill();
}

void BombHeiTailNrvFireBallHit::execute(al::NerveKeeper* a1)
{
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startMclAnim(host, "Blink");
        al::tryStartAction(host, "FireBallHit");
        al::addVelocityAgainstGravity(host, 60.0f);
    }
    host->updateVelocity();
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBombHeiTailNrvExplosion);
}

void BombHeiTailNrvLaunchFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    sead::Vector3f targetDir;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    BombHeiTail* host = (BombHeiTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Fall");
        vector2.setSub(host->mLaunchTarget, al::getTrans(host));
        targetDir = vector2;
        if (!al::normalizeOrZero(&targetDir)) {
            al::faceToDirection(host, targetDir);
            vector.setMul(targetDir, host->mMoveSpeed);
            velocity = vector;
            al::setVelocity(host, velocity);
        } else {
            al::setVelocityZero(host);
        }
    }
    if (!al::isOnGround(host, 0) || !al::isGreaterEqualStep(host, 0xA)) return;
    al::setNerve(host, &sBombHeiTailNrvLand);
}
