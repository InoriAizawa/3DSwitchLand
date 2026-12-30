#include "Enemy/GamaguchiKun.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKunItemType.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/GamaguchiKunNrvAppear.hpp"
#include "Library/Nerve/GamaguchiKunNrvBlowDown.hpp"
#include "Library/Nerve/GamaguchiKunNrvDown.hpp"
#include "Library/Nerve/GamaguchiKunNrvFallRun.hpp"
#include "Library/Nerve/GamaguchiKunNrvFallWander.hpp"
#include "Library/Nerve/GamaguchiKunNrvFind.hpp"
#include "Library/Nerve/GamaguchiKunNrvGoalKill.hpp"
#include "Library/Nerve/GamaguchiKunNrvHipDropSpew.hpp"
#include "Library/Nerve/GamaguchiKunNrvLandRun.hpp"
#include "Library/Nerve/GamaguchiKunNrvLandTail.hpp"
#include "Library/Nerve/GamaguchiKunNrvLandWander.hpp"
#include "Library/Nerve/GamaguchiKunNrvPressDownBlow.hpp"
#include "Library/Nerve/GamaguchiKunNrvPressDownPress.hpp"
#include "Library/Nerve/GamaguchiKunNrvReactionDamage.hpp"
#include "Library/Nerve/GamaguchiKunNrvReactionTail.hpp"
#include "Library/Nerve/GamaguchiKunNrvRecoverRun.hpp"
#include "Library/Nerve/GamaguchiKunNrvRecoverWander.hpp"
#include "Library/Nerve/GamaguchiKunNrvRun.hpp"
#include "Library/Nerve/GamaguchiKunNrvRunSide.hpp"
#include "Library/Nerve/GamaguchiKunNrvTrampled.hpp"
#include "Library/Nerve/GamaguchiKunNrvWander.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Util/IsFallNextMove.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool GamaguchiKun::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f coinTrans;
    sead::Vector3f vector3;
    sead::Vector3f blowVelocity;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    GamaguchiKunNrvPressDownPress* nextNerve;
    if (!mFlags.mIsDead && !al::isNerve(this, &sGamaguchiKunNrvHipDropSpew) && !al::isNerve(this, &sGamaguchiKunNrvPressDownPress) && !al::isNerve(this, &sGamaguchiKunNrvPressDownBlow) && !al::isNerve(this, &sGamaguchiKunNrvBlowDown) && !al::isNerve(this, &sGamaguchiKunNrvGoalKill)) {
        bool v6 = al::isSensorEnemyBody(self);
        if (v6) {
            if (!al::isMsg61(msg)) {
                if (!al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 1.0f)) {
                    if (mAppearItemNum < 5 && ((!al::isNerve(this, &sGamaguchiKunNrvTrampled) && !al::isNerve(this, &sGamaguchiKunNrvReactionTail)) || !al::isLessStep(this, 0xA)) && !al::isNerve(this, &sGamaguchiKunNrvHipDropSpew) && !al::isNerve(this, &sGamaguchiKunNrvPressDownPress) && !al::isNerve(this, &sGamaguchiKunNrvPressDownBlow) && !al::isNerve(this, &sGamaguchiKunNrvGoalKill) && !al::isNerve(this, &sGamaguchiKunNrvAppear) && (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerTailAttack(msg) || al::isMsgKickKouraAttack(msg) || al::isMsgKickStoneAttack(msg) || al::isMsgPlayerBoomerangAttack(msg) || rp::isMsgPlayerTrample(msg, other, self))) {
                        if (mAppearItemNum < 4) {
                            if (al::isMsgPlayerTailAttack(msg) || al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangAttack(msg)) {
                                al::calcDirBetweenSensorsH(&blowVelocity, other, self);
                                blowVelocity.setMul(blowVelocity, 1.0f);
                                blowVelocity.y = 60.0f;
                                al::setVelocity(this, blowVelocity);
                                vector.setMul(*rp::getPlayerVelocity(), 0.5f);
                                vector2 = vector;
                                al::addVelocity(this, vector2);
                            }
                            appearItem();
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, self, other);
                            if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) {
                                nextNerve = (GamaguchiKunNrvPressDownPress*)&sGamaguchiKunNrvTrampled;
                                goto LE6;
                            }
                            nextNerve = (GamaguchiKunNrvPressDownPress*)&sGamaguchiKunNrvReactionTail;
                            goto LE6;
                        }
                        if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) {
                            mPressDownMsg = msg;
                            mPressDownSensor = other;
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, self, other);
                            nextNerve = &sGamaguchiKunNrvPressDownPress;
                            goto LE6;
                        }
                        if (rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sGamaguchiKunNrvBlowDown)) return true;
                    }
                    if (al::isNerve(this, &sGamaguchiKunNrvHipDropSpew) || al::isNerve(this, &sGamaguchiKunNrvPressDownPress) || al::isNerve(this, &sGamaguchiKunNrvPressDownBlow) || al::isNerve(this, &sGamaguchiKunNrvBlowDown) || al::isNerve(this, &sGamaguchiKunNrvGoalKill)) return false;
                    if (rp::isMsgPlayerHipDropAll(msg)) {
                        nextNerve = (GamaguchiKunNrvPressDownPress*)&sGamaguchiKunNrvHipDropSpew;
                        goto LE6;
                    }
                    if ((!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgGororiAttack(msg) && !al::isMsgGororiBigAttack(msg)) || !rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sGamaguchiKunNrvBlowDown)) return false;
                }
                return true;
            }
            al::startHitReactionDeath(this);
            vector3.setAdd(al::getTrans(this), sGamaguchiKunCoinOffset);
            coinTrans = vector3;
            mCoinCharger->start(coinTrans, 0xA, false);
            al::onDrawClipping(this);
            nextNerve = (GamaguchiKunNrvPressDownPress*)&sGamaguchiKunNrvGoalKill;
        LE6:;
            al::setNerve(this, nextNerve);
            v6 = true;
        }
        return v6;
    }
    return false;
}

void GamaguchiKun::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f playerDir;
    if (!mFlags.mIsDead && !al::isNerve(this, &sGamaguchiKunNrvHipDropSpew) && !al::isNerve(this, &sGamaguchiKunNrvPressDownPress) && !al::isNerve(this, &sGamaguchiKunNrvPressDownBlow) && !al::isNerve(this, &sGamaguchiKunNrvBlowDown) && !al::isNerve(this, &sGamaguchiKunNrvGoalKill)) {
        if (al::isSensorEnemyBody(self)) {
            if (al::isSensorEnemy(other)) {
                al::sendMsgPushAndKillVelocityToTarget(this, self, other);
                return;
            }
            if (al::isSensorPlayer(other) && (al::isNerve(this, &sGamaguchiKunNrvAppear) || al::isNerve(this, &sGamaguchiKunNrvDown))) {
                al::sendMsg41(other, self);
                return;
            }
        }
        if (al::isSensorEnemyAttack(self)) {
            al::sendMsg41(other, self);
            if (al::isSensorPlayer(other) && (al::isNerve(this, &sGamaguchiKunNrvFallWander) || al::isNerve(this, &sGamaguchiKunNrvFallRun) || al::isNerve(this, &sGamaguchiKunNrvLandWander) || al::isNerve(this, &sGamaguchiKunNrvLandRun) || al::isNerve(this, &sGamaguchiKunNrvRecoverWander) || al::isNerve(this, &sGamaguchiKunNrvRecoverRun) || al::isNerve(this, &sGamaguchiKunNrvWander) || al::isNerve(this, &sGamaguchiKunNrvRun) || al::isNerve(this, &sGamaguchiKunNrvFind) || al::isNerve(this, &sGamaguchiKunNrvRunSide)) && al::sendMsgEnemyAttack(other, self)) {
                sead::Vector3f* playerPos = &rp::getPlayerPos();
                f32 x77 = playerPos->x;
                f32 y = playerPos->y;
                playerDir.z = playerPos->z;
                playerDir.x = x77;
                playerDir.y = y;
                playerDir.setSub(playerDir, al::getTrans(this));
                al::normalize(&playerDir);
                al::faceToDirection(this, playerDir);
                al::setNerve(this, &sGamaguchiKunNrvReactionDamage);
            }
        }
    }
}

// It has ten coins at most; false when none is left.
bool GamaguchiKun::spewCoin()
{
    sead::Vector3f vector18;
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f coinDir;
    sead::Vector3f coinVelocity;
    sead::Vector3f coinTrans;
    sead::Vector3f sideDir;
    sead::Vector3f vector;
    s32 isSpewed;
    if (0xA - mAppearItemNum <= 0) {
        isSpewed = 0;
    } else {
        sead::Vector3f* vector3f = &al::getTrans(this);
        sead::Vector3f* vector3f2 = &al::getFront(this);
        vector.setMul(*vector3f2, sGamaguchiKunItemOffset.z);
        vector4 = vector;
        vector6.setAdd(*vector3f, vector4);
        vector3 = vector6;
        sead::Vector3f* vector3f3 = &al::getGravity(this);
        vector10.setMul(*vector3f3, sGamaguchiKunItemOffset.y);
        vector5 = vector10;
        vector12.setSub(vector3, vector5);
        coinTrans = vector12;
        sead::Vector3f* vector3f4 = &al::getFront(this);
        sead::Vector3f* vector3f5 = &al::getGravity(this);
        f32 x31 = -vector3f5->z;
        f32 x32 = -vector3f5->y;
        vector9.x = -vector3f5->x;
        vector9.y = x32;
        vector9.z = x31;
        crossProduct(&sideDir, vector3f4, &vector9);
        sead::Vector3f* vector3f6 = &al::getFront(this);
        vector13.setMul(*vector3f6, sGamaguchiKunItemDir.z);
        vector2 = vector13;
        sead::Vector3f* vector3f7 = &al::getGravity(this);
        vector14.setMul(*vector3f7, sGamaguchiKunItemDir.y);
        vector11 = vector14;
        vector15.setSub(vector2, vector11);
        vector7 = vector15;
        vector16.setMul(sideDir, al::getRandom(-0.25f, 0.25f));
        vector8 = vector16;
        vector17.setAdd(vector7, vector8);
        coinDir = vector17;
        al::normalizeOrZero(&coinDir);
        vector18.setMul(coinDir, al::getRandom(-5.0f, 5.0f) + 40.0f);
        coinVelocity = vector18;
        rp::appearPopCoin(this, coinTrans, coinVelocity);
        mAppearItemNum++;
        isSpewed = 1;
    }
    return isSpewed;
}

void GamaguchiKun::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::onDrawClipping(this);
    al::tryStartAction(this, "Appear");
    al::setNerve(this, &sGamaguchiKunNrvAppear);
}

void GamaguchiKun::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    mCoinCharger = new CoinCharger(*info.mLayoutInitInfo);
    al::initNerve(this, &sGamaguchiKunNrvWander, 3);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, &sGamaguchiKunBlowDownParam, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sGamaguchiKunNrvBlowDown, "state:BlowDown");
    al::initNerveState(this, mStateBlowDown, &sGamaguchiKunNrvPressDownBlow, "state:PressDownBlow");
    void* p3 = operator new(32);
    void* p4 = p3;
    if (p4) {
        new (p4) WalkerStateWander(this, al::getFrontPtr(this), &sGamaguchiKunWalkerStateParam, &sGamaguchiKunWalkerStateWanderParam);
        p3 = p4;
    }
    mStateWander = (WalkerStateWander*)p3;
    al::initNerveState(this, (al::NerveStateBase*)p3, &sGamaguchiKunNrvWander, "state:Wander");
    al::tryGetArg0((s32*)&mItemType, info);
    switch (mItemType) {
    case cGamaguchiKunItemType_Coin:
        rp::initItemCoin(this, info, 0xA);
        break;
    case cGamaguchiKunItemType_KinokoSuper:
        rp::initItemKinokoSuper(this, info);
        break;
    case cGamaguchiKunItemType_FireFlower:
        rp::initItemFireFlower(this, info);
        break;
    case cGamaguchiKunItemType_SuperLeaf:
        rp::initItemSuperLeaf(this, info);
        break;
    case cGamaguchiKunItemType_OneUp:
        rp::initItemOneUp(this, info, 9);
        break;
    case cGamaguchiKunItemType_Poison:
        rp::initItemPoison(this, info);
        break;
    default:
        break;
    }
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (al::trySyncStageSwitchAppear(this)) return;
    al::setNerve(this, &sGamaguchiKunNrvWander);
    al::invalidateDrawClipping(this);
}

void GamaguchiKunNrvRun::execute(al::NerveKeeper* a1)
{
    sead::Vector3f fromPlayer;
    f32 gravityAccel;
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!al::isEqualString(al::getPlayingSklAnimName(host, 0), "Run")) al::tryStartAction(host, "Run");
        sead::Vector3f* vector3f = &al::getTrans(host);
        fromPlayer.setSub(*vector3f, rp::getPlayerPos());
        host->mRunDir = fromPlayer;
        al::normalize(&host->mRunDir);
    }
    if (al::isCollidedWall(host) || al::isFallNextMove(host, 120.0f, 150.0f, 200.0f)) {
        al::setVelocityZero(host);
        al::setNerve(host, &sGamaguchiKunNrvRunSide);
        return;
    }
    al::isOnGround(host, 0);
    if (al::isOnGround(host, 0)) {
        gravityAccel = 0.5f;
    } else {
        gravityAccel = 6.0f;
    }
    al::walkAndTurnToDirection(host, al::getFrontPtr(host), host->mRunDir, false, 1.3f, gravityAccel, 0.87f, 5.0f);
    if (!rp::isNearPlayer(host, 800.0f) || rp::isPlayerStatueOnGround()) {
        sead::Vector3f* vector3f2 = &al::getTrans(host);
        host->mStateWander->setWanderCenter(*vector3f2);
        al::setNerve(host, &sGamaguchiKunNrvWander);
        return;
    }
    if (al::isOnGround(host, 5)) return;
    al::setNerve(host, &sGamaguchiKunNrvFallRun);
}

void GamaguchiKun::control()
{
    if (mFlags.mIsDead || al::isNerve(this, &sGamaguchiKunNrvHipDropSpew) || al::isNerve(this, &sGamaguchiKunNrvPressDownPress) || al::isNerve(this, &sGamaguchiKunNrvPressDownBlow) || al::isNerve(this, &sGamaguchiKunNrvBlowDown) || al::isNerve(this, &sGamaguchiKunNrvGoalKill)) return;
    rp::killByDeathAreaOrFloorCode(this);
}

void GamaguchiKunNrvRunSide::execute(al::NerveKeeper* a1)
{
    ((GamaguchiKun*)a1->mHost)->exeRunSide();
}

GamaguchiKun::GamaguchiKun(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mAppearItemNum = 0;
    f32 x5 = sead::Vector3f::ez.x;
    f32 y = sead::Vector3f::ez.y;
    f32 z = sead::Vector3f::ez.z;
    mStateBlowDown = NULL;
    mRunSideDir.x = x5;
    mStateWander = NULL;
    mRunSideDir.y = y;
    mRunSideDir.z = z;
    f32 x6 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mItemType = cGamaguchiKunItemType_Coin;
    mPressDownMsg = 0;
    mPressDownSensor = NULL;
    mCoinCharger = NULL;
    mRunDir.x = x6;
    mRunDir.y = y2;
    mRunDir.z = z2;
}

void al::invalidateDrawClipping(al::LiveActor* actor)
{
    bool isClipped = actor->mFlags.mIsClipped;
    actor->mFlags.mIsDrawClipping = false;
    if (isClipped) {
        alActorSystemFunction::removeFromExecutorMovement(actor);
        al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
        if (hitSensorKeeper) hitSensorKeeper->invalidateBySystem();
        if (actor->getEffectKeeper()) actor->getEffectKeeper()->startClipped();
        if (actor->getAudioKeeper()) actor->getAudioKeeper()->invalidate();
    }
}

void GamaguchiKun::appearItem()
{
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f coinVelocity;
    sead::Vector3f itemTrans;
    sead::Vector3f vector2;
    sead::Vector3f itemDir;
    sead::Vector3f vector;
    sead::Vector3f randomVec;
    f32 z;
    if (0xA - mAppearItemNum > 0) {
        f32 y = sGamaguchiKunItemOffset.y;
        sead::Vector3f* vector3f = &al::getGravity(this);
        f32 x5 = -vector3f->x;
        f32 x6 = -vector3f->y;
        vector4.z = -vector3f->z;
        vector4.x = x5;
        vector4.y = x6;
        vector.setMul(vector4, y);
        f32 y2 = vector.y;
        z = vector.z;
        vector5.x = vector.x;
        vector5.y = y2;
        vector5.z = z;
        f32 z2 = sGamaguchiKunItemOffset.z;
        vector6.setMul(al::getFront(this), z2);
        f32 y3 = vector6.y;
        f32 z3 = vector6.z;
        vector2.x = vector6.x;
        vector2.y = y3;
        vector2.z = z3;
        vector9.setAdd(vector5, vector2);
        f32 x21 = vector9.x;
        f32 y4 = vector9.y;
        f32 z4 = vector9.z;
        vector3.x = x21;
        vector3.y = y4;
        vector3.z = z4;
        itemTrans.x = x21;
        itemTrans.y = y4;
        itemTrans.z = z4;
        itemTrans.setAdd(itemTrans, al::getTrans(this));
        f32 y5 = sGamaguchiKunItemDir.y;
        sead::Vector3f* vector3f2 = &al::getGravity(this);
        f32 x30 = -vector3f2->y;
        f32 x31 = -vector3f2->z;
        vector8.x = -vector3f2->x;
        vector8.y = x30;
        vector8.z = x31;
        vector10.setMul(vector8, y5);
        f32 y6 = vector10.y;
        f32 z5 = vector10.z;
        vector7.x = vector10.x;
        vector7.y = y6;
        vector7.z = z5;
        f32 z6 = sGamaguchiKunItemDir.z;
        vector11.setMul(al::getFront(this), z6);
        f32 y7 = vector11.y;
        f32 z7 = vector11.z;
        vector3.x = vector11.x;
        vector3.y = y7;
        vector3.z = z7;
        vector12.setAdd(vector7, vector3);
        f32 x46 = vector12.x;
        f32 y8 = vector12.y;
        f32 z8 = vector12.z;
        vector2.x = x46;
        vector2.y = y8;
        vector2.z = z8;
        itemDir.x = x46;
        itemDir.y = y8;
        itemDir.z = z8;
        al::normalize(&itemDir);
        switch (mItemType) {
        case cGamaguchiKunItemType_Coin:
            al::getRandomVector(&randomVec, 0.1f);
            vector13.setAdd(itemDir, randomVec);
            coinVelocity = vector13;
            if (al::normalizeOrZero(&coinVelocity)) {
                coinVelocity.x = sead::Vector3f::ey.x;
                coinVelocity.y = flt((s32)data_004305D8);
                coinVelocity.z = data_004305DC;
            }
            al::setVecLength(&coinVelocity, 35.0f);
            rp::appearPopCoin(this, itemTrans, coinVelocity);
            break;
        case cGamaguchiKunItemType_KinokoSuper:
            rp::appearItemKinokoSuper(this, itemTrans, al::getQuat(this));
            break;
        case cGamaguchiKunItemType_FireFlower:
            rp::appearItemFireFlower(this, itemTrans, al::getQuat(this));
            break;
        case cGamaguchiKunItemType_SuperLeaf:
            rp::appearItemSuperLeaf(this, itemTrans, al::getQuat(this));
            break;
        case cGamaguchiKunItemType_OneUp:
            rp::appearOneUpPopUpForward(this, itemTrans, al::getQuat(this));
            break;
        case cGamaguchiKunItemType_Poison:
            rp::appearItemPoison(this, itemTrans, al::getQuat(this));
            break;
        default:
            break;
        }
        mAppearItemNum++;
    }
}

bool al::isMsg61(u32 msg)
{
    return (s32)msg == 0x3D ? 1 : 0;
}

void rp::appearOneUpPopUpForward(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    sead::Quatf sideQuat;
    al::ISceneObj* itemDirector = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(itemDirector, 0x52) == 0) {
        s32 oneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (oneUp != 0) oneUp += 0x64;
        vcall<void>(oneUp, 0x8, (s32)&trans, (s32)&quat);
        return;
    }
    sideQuat = quat;
    al::rotateQuatYDirDegree(&sideQuat, sideQuat, -30.0f);
    s32 oneUp3 = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
    if (oneUp3 != 0) oneUp3 += 0x64;
    vcall<void>(oneUp3, 0x8, (s32)&trans, (s32)&sideQuat);
    al::rotateQuatYDirDegree(&sideQuat, sideQuat, 60.0f);
    s32 oneUp5 = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
    if (oneUp5 != 0) oneUp5 += 0x64;
    vcall<void>(oneUp5, 0x8, (s32)&trans, (s32)&sideQuat);
}

void rp::appearPopCoin(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& velocity)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) == 0 || !((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) return;
    (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor))->appearWithVelocity(trans, velocity, false);
}

void al::setVecLength(sead::Vector3f* vec, f32 length)
{
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    f32 x2 = __builtin_sqrtf(x * x + y * y + z * z);
    if (x2 > 0.0f) {
        f32 x3 = length / x2;
        vec->x = x * x3;
        vec->y = y * x3;
        vec->z = z * x3;
    }
}

void rp::appearItemFireFlower(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 fireFlower = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
    if (fireFlower != 0) fireFlower += 0x60;
    vcall<void>(fireFlower, 0xC, (s32)&trans, (s32)&quat);
}

void rp::appearItemPoison(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 poison = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoison(actor);
    if (poison != 0) poison += 0x64;
    vcall<void>(poison, 0xC, (s32)&trans, (s32)&quat);
}

void GamaguchiKunNrvDown::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Down");
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isGreaterStep(host, 0x3C)) return;
    al::setNerve(host, &sGamaguchiKunNrvRecoverRun);
}

void GamaguchiKunNrvFind::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Find");
    if (al::isActionEnd(host)) {
        al::setNerve(host, &sGamaguchiKunNrvRun);
        return;
    }
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!rp::isNearPlayer(host, 600.0f)) return;
    rp::turnToTargetDegree(host, rp::getPlayerPos(), 5.0f);
}

void GamaguchiKunNrvAppear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f fromPlayer;
    sead::Vector3f jumpVelocity;
    sead::Vector3f vector;
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Appear");
        sead::Vector3f* vector3f = &al::getTrans(host);
        f32 x9 = vector3f->x;
        f32 y = vector3f->y;
        fromPlayer.z = vector3f->z;
        fromPlayer.x = x9;
        fromPlayer.y = y;
        fromPlayer.setSub(fromPlayer, rp::getPlayerPos());
        al::normalize(&fromPlayer);
        al::addVelocityAgainstGravity(host, 90.0f);
        vector.setMul(fromPlayer, 30.0f);
        jumpVelocity = vector;
        al::addVelocity(host, jumpVelocity);
    }
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    rp::turnToTargetDegree(host, rp::getPlayerPos(), 5.0f);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvFallRun);
}

void GamaguchiKunNrvReactionDamage::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ReactionDamage");
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sGamaguchiKunNrvWander);
}

void GamaguchiKunNrvWander::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    al::updateNerveState(host);
    if (!al::isOnGround(host, 5)) {
        al::setNerve(host, &sGamaguchiKunNrvFallWander);
        return;
    }
    if (rp::isPlayerStatueOnGround() || !rp::isPlayerInWalkerSight(host, al::getFront(host), &sGamaguchiKunWalkerStateParam)) return;
    al::setNerve(host, &sGamaguchiKunNrvFind);
}

void GamaguchiKunNrvBlowDown::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isStep(host, 0xA)) {
        s32 restItemNum = 0xA - host->mAppearItemNum;
        if (host->mItemType == cGamaguchiKunItemType_Coin) {
            rp::appearPopCoins(host, al::getTrans(host), restItemNum, NULL, 1.0f);
        } else {
            while (restItemNum > 0) {
                host->appearItem();
                restItemNum--;
            }
        }
    }
    if (!al::updateNerveState(host)) return;
    host->kill();
}

void GamaguchiKunNrvGoalKill::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::hideModelIfShow(host);
    host->mCoinCharger->updateNerve();
    if (!host->mCoinCharger->isEnd()) return;
    host->kill();
}

void GamaguchiKunNrvTrampled::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    sead::Vector3f vector;
    s32 turnSign;
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* front = &al::getFront(host);
        host->mRunDir.x = front->x;
        host->mRunDir.y = front->y;
        host->mRunDir.z = front->z;
        if (al::getRandom() > 0.5f) {
            turnSign = 1;
        } else {
            turnSign = -1;
        }
        al::rotateVectorDegreeY(&host->mRunDir, (f32)turnSign * al::getRandom(90.0f, 45.0f));
        vector.setMul(al::getFront(host), 0.0f);
        velocity = vector;
        al::setVelocity(host, velocity);
        al::tryStartAction(host, "Trampled");
    }
    sead::Vector3f* vector3f2 = &al::getFront(host);
    al::rotateVecToVec(al::getFrontPtr(host), vector3f2, &host->mRunDir, 15.0f);
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvDown);
}

void GamaguchiKunNrvFallRun::execute(al::NerveKeeper* a1)
{
    f32 gravityAccel;
    f32 velocityScale;
    const char* actionName;
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fall");
    if (al::isOnGround(host, 0)) {
        gravityAccel = 0.5f;
    } else {
        gravityAccel = 4.0f;
    }
    al::addVelocityToGravity(host, gravityAccel);
    if (al::isOnGround(host, 0)) {
        velocityScale = 0.99f;
    } else {
        velocityScale = 0.998f;
    }
    al::scaleVelocity(host, velocityScale);
    if (al::isOnGround(host, 0)) {
        if (!al::isSklAnimPlaying(host, "Land", 0) && !al::isSklAnimPlaying(host, "Bound", 0)) {
            actionName = "Bound";
        } else {
            actionName = "Land";
        }
        al::tryStartAction(host, actionName);
    }
    if (!host->updateBounce(0.4f)) return;
    al::invalidateDrawClipping(host);
    al::setVelocityZero(host);
    al::setNerve(host, &sGamaguchiKunNrvLandRun);
}

void GamaguchiKunNrvLandRun::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvRecoverRun);
}

void GamaguchiKunNrvHipDropSpew::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "HipDropSpew");
        al::setVelocityZero(host);
    }
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isGreaterEqualStep(host, 2)) return;
    if (host->mItemType == cGamaguchiKunItemType_Coin) {
        host->spewCoin();
    } else {
        host->appearItem();
    }
    if (0xA - host->mAppearItemNum > 0) {
        al::setNerve(host, &sGamaguchiKunNrvHipDropSpew);
        return;
    }
    al::startHitReactionDeath(host);
    host->kill();
}

void GamaguchiKunNrvLandTail::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvDown);
}

void GamaguchiKunNrvFallWander::execute(al::NerveKeeper* a1)
{
    f32 gravityAccel;
    f32 velocityScale;
    const char* actionName;
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fall");
    if (al::isOnGround(host, 0)) {
        gravityAccel = 0.5f;
    } else {
        gravityAccel = 4.0f;
    }
    al::addVelocityToGravity(host, gravityAccel);
    if (al::isOnGround(host, 0)) {
        velocityScale = 0.99f;
    } else {
        velocityScale = 0.998f;
    }
    al::scaleVelocity(host, velocityScale);
    if (al::isOnGround(host, 0)) {
        if (!al::isSklAnimPlaying(host, "Land", 0) && !al::isSklAnimPlaying(host, "Bound", 0)) {
            actionName = "Bound";
        } else {
            actionName = "Land";
        }
        al::tryStartAction(host, actionName);
    }
    if (!host->updateBounce(0.4f)) return;
    al::setVelocityZero(host);
    al::setNerve(host, &sGamaguchiKunNrvLandWander);
}

void GamaguchiKunNrvLandWander::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvRecoverWander);
}

void GamaguchiKunNrvReactionTail::execute(al::NerveKeeper* a1)
{
    f32 gravityAccel;
    f32 velocityScale;
    const char* actionName;
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ReactionTail");
    if (al::isOnGround(host, 0)) {
        gravityAccel = 0.5f;
    } else {
        gravityAccel = 6.0f;
    }
    f32 x18 = gravityAccel;
    if (al::isOnGround(host, 0)) {
        velocityScale = 0.6f;
    } else {
        velocityScale = 0.997f;
    }
    al::addVelocityToGravity(host, x18);
    al::scaleVelocity(host, velocityScale);
    if (al::isOnGround(host, 0)) {
        if (!al::isSklAnimPlaying(host, "Land", 0) && !al::isSklAnimPlaying(host, "Bound", 0)) {
            actionName = "Bound";
        } else {
            actionName = "Land";
        }
        al::tryStartAction(host, actionName);
    }
    if (!host->updateBounce(0.8f)) return;
    al::setVelocityZero(host);
    al::setNerve(host, &sGamaguchiKunNrvLandTail);
}

void GamaguchiKunNrvPressDownBlow::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::onCollide(host);
        al::HitSensor* bodySensor = al::getHitSensor(host, "Body");
        rp::startHitReactionAttackerByMsg(host->mPressDownMsg, bodySensor, host->mPressDownSensor);
        if (!al::isMsgPlayerTrample(host->mPressDownMsg)) rp::startHitReactionBlowHitByMsg(host->mPressDownMsg, host, bodySensor, host->mPressDownSensor);
        host->mStateBlowDown->setBlowDirFromSensor(bodySensor);
        host->mStateBlowDown->mActionName = "PressDownBlow";
    }
    if (al::isStep(host, 0xA)) {
        s32 restItemNum = 0xA - host->mAppearItemNum;
        if (host->mItemType == cGamaguchiKunItemType_Coin) {
            rp::appearPopCoins(host, al::getTrans(host), restItemNum, NULL, 1.0f);
        } else {
            while (restItemNum > 0) {
                host->appearItem();
                restItemNum--;
            }
        }
    }
    if (!al::updateNerveState(host)) return;
    host->kill();
}

void GamaguchiKunNrvRecoverRun::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Recover");
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvRun);
}

void GamaguchiKunNrvPressDownPress::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "PressDownPress");
        host->appearItem();
    }
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvPressDownBlow);
}

void GamaguchiKunNrvRecoverWander::execute(al::NerveKeeper* a1)
{
    GamaguchiKun* host = (GamaguchiKun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Recover");
    rp::updateWalkerVelocity(host, &sGamaguchiKunWalkerStateParam);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGamaguchiKunNrvWander);
}
