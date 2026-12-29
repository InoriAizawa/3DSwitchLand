#include "Enemy/Hoppun.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/HoppunItemType.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KillerTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Nerve/HoppunNrvAttack.hpp"
#include "Library/Nerve/HoppunNrvBlowDown.hpp"
#include "Library/Nerve/HoppunNrvDie.hpp"
#include "Library/Nerve/HoppunNrvFall.hpp"
#include "Library/Nerve/HoppunNrvFind.hpp"
#include "Library/Nerve/HoppunNrvFloorTouch.hpp"
#include "Library/Nerve/HoppunNrvHide.hpp"
#include "Library/Nerve/HoppunNrvJump.hpp"
#include "Library/Nerve/HoppunNrvJumpFall.hpp"
#include "Library/Nerve/HoppunNrvJumpStart.hpp"
#include "Library/Nerve/HoppunNrvLand.hpp"
#include "Library/Nerve/HoppunNrvTrampled.hpp"
#include "Library/Nerve/HoppunNrvTurn.hpp"
#include "Library/Nerve/HoppunNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerFireBallExeMove.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D76B4[];

bool al::isSensorDossun(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_Dossun ? 1 : 0;
}

bool rp::isMsgPlayerTrampleFromAbove(u32 msg, al::HitSensor* other, al::HitSensor* self, f32 speed)
{
    sead::Vector3f dirToOther;
    sead::Vector3f vector;
    s32 isFromAbove;
    if ((s32)msg != 3) return false;
    vector.setSub(other->mPosition, self->mPosition);
    dirToOther = vector;
    sead::Vector3f* gravity = &al::getGravity(self->mParentActor);
    f32 x9 = gravity->x;
    f32 y = gravity->y;
    f32 z = gravity->z;
    al::normalize(&dirToOther);
    if (dirToOther.x * x9 + dirToOther.y * y + dirToOther.z * z >= 0.34202015f) {
        sead::Vector3f* otherVelocity = &al::getVelocity(other->mParentActor);
        if (!(-speed <= x9 * otherVelocity->x + y * otherVelocity->y + z * otherVelocity->z)) {
            isFromAbove = 1;
            return isFromAbove;
        }
    }
    isFromAbove = 0;
    return isFromAbove;
}

// The actor then doesn't touch its own collision parts, nor those with another special purpose.
void al::setColliderFilterSpecialPurpose_001E9848(al::LiveActor* actor, const char* purposeName)
{
    void* filter;
    void* p = operator new(0xC);
    if (!p) {
        filter = NULL;
    } else {
        filter = p;
        void* p3 = operator new(8);
        if (p3) {
            field<s32>(p3, 0x0) = (s32)data_003D78B8;
            field<s32>(p3, 0x4) = (s32)purposeName;
        }
        void* p4 = operator new(8);
        if (p4) {
            field<s32>(p4, 0x0) = (s32)data_003D74A4;
            field<s32>(p4, 0x4) = (s32)actor;
        }
        field<s32>(filter, 0x8) = (s32)p4;
        field<s32>(filter, 0x0) = (s32)data_003D76B4;
        field<s32>(filter, 0x4) = (s32)p3;
    }
    actor->mCollider->setCollisionPartsFilter((al::CollisionPartsFilterBase*)filter);
}

bool al::isValidCollisionParts(al::LiveActor* actor)
{
    return actor->mCollisionParts->mIsValid;
}

bool Hoppun::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 v13;
    if (!mFlags.mIsDead && !al::isNerve(this, &sHoppunNrvBlowDown) && !al::isNerve(this, &sHoppunNrvDie)) {
        if (!al::isSensorEnemy(other) || al::isNerve(this, &sHoppunNrvHide) || al::isNerve(this, &sHoppunNrvFall) || al::isNerve(this, &sHoppunNrvTurn) || al::isNerve(this, &sHoppunNrvJumpStart) || (al::isNerve(this, &sHoppunNrvJump) && al::isLessStep(this, 0xA))) {
            if (al::isMsgPlayerFloorTouch(msg)) {
                s32 floorTouchTimer = mFloorTouchTimer;
                mFloorTouchTimer = 3;
                if (floorTouchTimer == 0) {
                    al::setNerve(this, &sHoppunNrvFloorTouch);
                    v13 = 1;
                    return v13;
                }
            }
            if (!rp::isMsgEnemyAttack(msg) || !al::isSensorDossun(other)) {
                if (al::isMsgPlayerFireBallAttack(msg) && mFireBallInvalidTimer == 0) {
                    mFireBallInvalidTimer = 3;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    rp::reflectFireBall(other, self);
                    return false;
                }
                if (!isMsgDefeat(msg, other, self)) {
                    if (al::isMsgPlayerInvincibleAttack(msg) && rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sHoppunNrvBlowDown)) {
                        v13 = 1;
                        return v13;
                    }
                    if (al::isNerve(this, &sHoppunNrvWait) || !al::isSensorName(self, "Body1") || !al::isSensorPlayer(other) || !rp::isMsgPlayerTrample(msg, other, self) || al::isNerve(this, &sHoppunNrvTrampled)) return false;
                    al::startHitReaction(this, "\223\245\202\335\224\275\211\236" /* 踏み反応 */, other, self);
                    al::setNerve(this, &sHoppunNrvTrampled);
                    return true;
                }
                rp::startHitReactionAttackerByMsg(msg, self, other);
                rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                if (al::isMsgUpperPunch(msg) || al::isMsg3(msg)) al::startHitReactionBlowHitDirect(this, other, self);
            } else {
                al::startHitReactionPressDown(this);
            }
            mStateBlowDown->mMsg = msg;
            al::setNerve(this, &sHoppunNrvDie);
            return true;
        }
        al::setNerve(this, &sHoppunNrvFall);
    }
    return false;
}

void HoppunNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f verticalVelocity;
    sead::Vector3f velocity;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f jumpVelocity2;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f jumpVelocity;
    sead::Vector3f vector2;
    sead::Vector3f frontDir;
    sead::Vector3f horizontalVelocity;
    sead::Vector3f upArrow;
    sead::Vector3f upDir;
    sead::Vector3f arrowStart;
    sead::Vector3f newVelocity;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateClipping(host);
        al::tryStartAction(host, "JumpWait");
        al::calcFrontDirByQuat(&frontDir, host);
        vector2.setMul(frontDir, 12.0f);
        y = vector2.y;
        z = vector2.z;
        jumpVelocity.x = vector2.x;
        jumpVelocity.y = y;
        jumpVelocity.z = z;
        al::addVelocity(host, jumpVelocity);
        al::addVelocityAgainstGravity(host, 77.0f);
    }
    host->updateVelocity();
    al::calcUpDirByQuat(&upDir, host);
    jumpVelocity2.setMul(upDir, 25.5f);
    f32 y2 = jumpVelocity2.y;
    f32 z2 = jumpVelocity2.z;
    upArrow.x = jumpVelocity2.x;
    upArrow.y = y2;
    upArrow.z = z2;
    sead::Vector3f* vector3f = &al::getTrans(host);
    vector7.setMul(upDir, 100.0f);
    f32 y3 = vector7.y;
    f32 z3 = vector7.z;
    vector4.x = vector7.x;
    vector4.y = y3;
    vector4.z = z3;
    vector9.setAdd(*vector3f, vector4);
    f32 y4 = vector9.y;
    f32 z4 = vector9.z;
    arrowStart.x = vector9.x;
    arrowStart.y = y4;
    arrowStart.z = z4;
    if (!al::getFirstPolyOnArrow(NULL, NULL, arrowStart, upArrow, NULL, NULL)) {
        sead::Vector3f* vector3f2 = &al::getVelocity(host);
        if (0x40F9999A > bits(vector3f2->y)) {
            al::setNerve(host, &sHoppunNrvJumpFall);
            return;
        }
        if (al::isOnGround(host, 0)) al::setNerve(host, &sHoppunNrvLand);
    } else {
        sead::Vector3f* vector3f3 = &al::getVelocity(host);
        f32 x70 = vector3f3->x;
        f32 y5 = vector3f3->y;
        velocity.z = vector3f3->z;
        velocity.x = x70;
        velocity.y = y5;
        sead::Vector3f* vector3f4 = al::getVelocityPtr(host);
        al::verticalizeVec(vector3f4, al::getGravity(host), *vector3f4);
        vector.setSub(velocity, al::getVelocity(host));
        f32 x91 = vector.x;
        f32 y6 = vector.y;
        f32 z5 = vector.z;
        vector5.x = x91;
        vector5.y = y6;
        vector5.z = z5;
        verticalVelocity.x = x91;
        verticalVelocity.y = y6;
        verticalVelocity.z = z5;
        vector3.setMul(al::getVelocity(host), 0.5f);
        horizontalVelocity = vector3;
        vector6.setMul(verticalVelocity, 0.0f);
        f32 y7 = vector6.y;
        f32 z6 = vector6.z;
        vector5.x = vector6.x;
        vector5.y = y7;
        vector5.z = z6;
        vector8.setAdd(horizontalVelocity, vector5);
        newVelocity = vector8;
        al::setVelocity(host, newVelocity);
        al::setNerve(host, &sHoppunNrvAttack);
    }
}

void Hoppun::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sHoppunNrvBlowDown) && !al::isNerve(this, &sHoppunNrvDie) && !al::isNerve(this, &sHoppunNrvWait) && !al::isNerve(this, &sHoppunNrvFloorTouch)) {
        if (!al::isValidCollisionParts(this) && al::isSensorEnemyBody(self)) {
            al::sendMsg42(other, self);
            if (al::isSensorEnemy(other)) {
                al::sendMsg41(other, self);
                return;
            }
        }
        if (al::isNerve(this, &sHoppunNrvAttack) && al::isSensorEnemyAttack(self) && al::isSensorPlayer(other)) {
            al::sendMsg41(other, self);
            rp::sendMsgEnemyAttackUnlessTrampled(other, self);
        }
    }
}

void Hoppun::init(const al::ActorInitInfo& info)
{
    sead::Vector3f shadowSize;
    f32 shadowScale;
    sead::Vector3f scaledShadowSize;
    sead::Vector3f vector;
    al::initActor(this, info);
    al::initNerve(this, &sHoppunNrvHide, 1);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, &sHoppunBlowDownParam, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sHoppunNrvBlowDown, "state:BlowDown");
    if (al::tryGetArg0((s32*)&mItemType, info)) {
        switch (mItemType) {
        case cHoppunItemType_Coin:
            rp::initItemCountUpCoin(this, info, 1);
            break;
        case cHoppunItemType_KinokoSuper:
            rp::initItemKinokoSuper(this, info);
            break;
        case cHoppunItemType_FireFlower:
            rp::initItemFireFlower(this, info);
            break;
        case cHoppunItemType_SuperLeaf:
            rp::initItemSuperLeaf(this, info);
            break;
        case cHoppunItemType_OneUp:
            rp::initItemOneUp(this, info, 1);
            break;
        case cHoppunItemType_Poison:
            rp::initItemPoison(this, info);
            break;
        default:
            break;
        }
    }
    sead::Vector3f* vector3f = al::getShadowSize(this, "Body");
    f32 x41 = vector3f->x;
    f32 y = vector3f->y;
    shadowSize.z = vector3f->z;
    shadowSize.x = x41;
    shadowSize.y = y;
    if (al::tryGetArg4(&shadowSize.y, info)) al::setShadowSize(this, "Body", shadowSize);
    if (al::tryGetArg5(&shadowScale, info)) {
        vector.setMul(shadowSize, shadowScale * 0.01f);
        scaledShadowSize = vector;
        al::setShadowSize(this, "Body", scaledShadowSize);
    }
    al::setColliderFilterSpecialPurpose_001E9848(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    if (mEnemyCounter && mItemType != cHoppunItemType_SuperLeaf) rp::initItemSuperLeaf(this, info);
    al::BreakModel* breakModel = new al::BreakModel(this, "\203\172\203\142\203\166\203\223(\211\363\202\352\203\202\203\146\203\213)" /* ホップン(壊れモデル) */, "HoppunBreak", NULL, "Break");
    mBreakModel = breakModel;
    vcall<void>(breakModel, 0x4, (s32)&info);
    rp::initItemCoin(this, info, 1);
    makeActorAppeared();
}

void HoppunNrvDie::execute(al::NerveKeeper* a1)
{
    ((Hoppun*)a1->mHost)->exeDie();
}

void Hoppun::control()
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sHoppunNrvBlowDown) && !al::isNerve(this, &sHoppunNrvDie) && !rp::killByDeathAreaOrFloorCode(this)) {
        s32 floorTouchTimer = mFloorTouchTimer;
        if (floorTouchTimer > 0) mFloorTouchTimer = floorTouchTimer - 1;
        s32 fireBallInvalidTimer = mFireBallInvalidTimer;
        if (fireBallInvalidTimer > 0) mFireBallInvalidTimer = fireBallInvalidTimer - 1;
    }
}

void Hoppun::setEnemyCounter(EnemyCounter* counter)
{
    mEnemyCounter = counter;
}

Hoppun::Hoppun(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBreakModel = NULL;
    mStateBlowDown = NULL;
    mItemType = cHoppunItemType_Coin;
    mFloorTouchTimer = 0;
    mFireBallInvalidTimer = 0;
    mEnemyCounter = NULL;
}

void HoppunNrvFall::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "Wait");
    }
    host->updateVelocity();
    sead::Vector3f* vector3f = al::getVelocityPtr(host);
    al::parallelizeVec(vector3f, al::getGravity(host), *vector3f);
    if (!al::isOnGround(host, 0)) return;
    al::setNerve(host, &sHoppunNrvTurn);
}

void HoppunNrvFind::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Find");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sHoppunNrvJumpStart);
}

void HoppunNrvLand::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) al::validateClipping(host);
    host->updateVelocity();
    if (rp::isPlayerStatueOnGround()) {
        al::setNerve(host, &sHoppunNrvWait);
        return;
    }
    if (!al::isGreaterStep(host, 0xA)) return;
    al::setNerve(host, &sHoppunNrvTurn);
}

void HoppunNrvTurn::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Turn");
    host->updateVelocity();
    rp::turnToTargetDegree(host, rp::getPlayerPos(), 20.0f);
    if (!al::isGreaterStep(host, 0xF)) return;
    al::setNerve(host, &sHoppunNrvJumpStart);
}

void HoppunNrvWait::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    host->updateVelocity();
    if (!al::isGreaterStep(host, 5) || !al::isOnGround(host, 0) || rp::isPlayerStatueOnGround()) return;
    al::setNerve(host, &sHoppunNrvTurn);
}

void HoppunNrvAttack::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Attack");
    host->updateVelocity();
    if (!al::isOnGround(host, 0)) return;
    al::setNerve(host, &sHoppunNrvLand);
    al::tryStartAction(host, "Land");
}

void HoppunNrvHide::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Hide");
    if (rp::isPlayerStatueOnGround() || !al::isNear(host, al::getPlayerActor(), 300.0f)) return;
    al::setNerve(host, &sHoppunNrvFind);
}

void HoppunNrvTrampled::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateClipping(host);
        al::setVelocityZero(host);
    }
    host->updateVelocity();
    sead::Vector3f* vector3f = al::getVelocityPtr(host);
    al::parallelizeVec(vector3f, al::getGravity(host), *vector3f);
    if (!al::isGreaterStep(host, 0xA)) return;
    al::setNerve(host, &sHoppunNrvWait);
}

void HoppunNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    al::setNerve(host, &sHoppunNrvDie);
}

void HoppunNrvJumpFall::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    host->updateVelocity();
    sead::Vector3f* vector3f = &al::getVelocity(host);
    if (vector3f->y < -2.0f) {
        al::setNerve(host, &sHoppunNrvAttack);
        return;
    }
    if (!al::isOnGround(host, 0)) return;
    al::setNerve(host, &sHoppunNrvLand);
}

void HoppunNrvJumpStart::execute(al::NerveKeeper* a1)
{
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "JumpStart");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sHoppunNrvJump);
}

void HoppunNrvFloorTouch::execute(al::NerveKeeper* a1)
{
    HoppunNrvWait* hoppunNrvWait;
    Hoppun* host = (Hoppun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        al::setVelocityZero(host);
    }
    host->updateVelocity();
    if (!al::isGreaterStep(host, 0x14) || host->mFloorTouchTimer != 0) return;
    if (al::isOnGround(host, 0)) {
        hoppunNrvWait = &sHoppunNrvWait;
    } else {
        hoppunNrvWait = (HoppunNrvWait*)&sHoppunNrvJump;
    }
    al::setNerve(host, hoppunNrvWait);
}

bool Hoppun::isMsgDefeat(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f dirToOther;
    if (!al::isValidCollisionParts(this)) {
        if (al::isMsgPlayerBoomerangReflect(msg)) return true;
    } else if (al::isMsg21(msg) || al::isMsg34(msg) || rp::isMsgHipDrop5Or8(msg) || al::isMsgPlayerRollingAttack(msg) || al::isMsgUpperPunch(msg)) {
        return true;
    }
    if (al::isSensorEnemyBody(self)) {
        if (al::isMsgPlayerStatueTouch(msg)) {
            f32 x = other->mPosition.x;
            f32 y = other->mPosition.y;
            dirToOther.z = other->mPosition.z;
            dirToOther.x = x;
            dirToOther.y = y;
            dirToOther.setSub(dirToOther, self->mPosition);
            if (!al::normalizeOrZero(&dirToOther)) {
                sead::Vector3f* velocity = &al::getVelocity(this);
                if (dirToOther.x * velocity->x + dirToOther.y * velocity->y + dirToOther.z * velocity->z > 10.0f) return true;
            }
        }
        if (al::isMsgKickStoneAttack(msg) || rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f) || al::isMsgKickKouraReflect(msg) || rp::isMsgPlayerHipDropAll(msg) || rp::isMsgRollingAttack15(msg) || rp::isMsgPlayerTrampleFromAbove(msg, other, self, 10.0f)) return true;
    }
    return false;
}
