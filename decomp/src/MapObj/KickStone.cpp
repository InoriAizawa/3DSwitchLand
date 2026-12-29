#include "MapObj/KickStone.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemAppearUtil.hpp"
#include "Item/ItemType.hpp"
#include "Item/KickKouraParts.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorRotateY.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KickStoneNrvBury.hpp"
#include "Library/Nerve/KickStoneNrvHole.hpp"
#include "Library/Nerve/KickStoneNrvKick.hpp"
#include "Library/Nerve/KickStoneNrvSink.hpp"
#include "Library/Nerve/KickStoneNrvWait.hpp"
#include "Library/Nerve/KickStoneStateHoleNrvFall.hpp"
#include "Library/Nerve/KoopaCollapseStepNrvFall.hpp"
#include "Library/Nerve/KoopaCollapseStepNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sound/SeStartWithPitch.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStoneStateHole.hpp"
#include "MapObj/KoopaCollapseStep.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Npc/Kinopio.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void KoopaCollapseStep::startFallBySwitch()
{
    if (al::isNerve(this, &sKoopaCollapseStepNrvFall)) return;
    al::startNerveAction(this, "FallWait");
    al::invalidateClipping(this);
}

void KoopaCollapseStep::startSignBySwitch()
{
    if (!al::isNerve(this, &sKoopaCollapseStepNrvWait)) return;
    al::startNerveAction(this, "SignWait");
    al::invalidateClipping(this);
}

bool KickStoneStateHole::tryStart(al::HitSensor* self, al::HitSensor* other)
{
    s32 b7c[23];
    bool v = al::sendMsg36(other, self);
    if (v) {
        s32 x5 = bits(other->mPosition.x);
        s32 y = bits(other->mPosition.y);
        field<s32>(b7c, 0x40) = bits(other->mPosition.z);
        field<s32>(b7c, 0x38) = x5;
        field<s32>(b7c, 0x3C) = y;
        s32 x6 = bits(sead::Vector3f::ey.x);
        S_001EBDCC* s_001EBDCC = data_004305D8;
        field<s32>(b7c, 0x8) = bits(data_004305DC);
        field<s32>(b7c, 0x0) = x6;
        field<s32>(b7c, 0x4) = (s32)s_001EBDCC;
        f32 radius = self->mRadius;
        sead::Vector3f* vector3f = &al::getTrans(mKickStone);
        ((sead::Vector3f*)((s32)b7c + 0x50))->setAdd(*vector3f, al::getVelocity(mKickStone));
        copy<3>((void*)((s32)b7c + 0x44), (void*)((s32)b7c + 0x50));
        ((sead::Vector3f*)((s32)b7c + 0xC))->setSub(*(sead::Vector3f*)((s32)b7c + 0x44), *(sead::Vector3f*)((s32)b7c + 0x38));
        f32 x20 = field<f32>(b7c, 0xC);
        f32 x21 = field<f32>(b7c, 0x10);
        f32 x22 = field<f32>(b7c, 0x14);
        field<f32>(b7c, 0x2C) = x20;
        field<f32>(b7c, 0x30) = x21;
        field<f32>(b7c, 0x34) = x22;
        f32 height = x20 * field<f32>(b7c, 0x0) + x21 * field<f32>(b7c, 0x4) + x22 * field<f32>(b7c, 0x8);
        if (!(height > radius)) {
            if (height < 0.0f) {
                sead::Vector3f* vector3f2 = &al::getVelocity(mKickStone);
                if (vector3f2->x * field<f32>(b7c, 0x0) + vector3f2->y * field<f32>(b7c, 0x4) + vector3f2->z * field<f32>(b7c, 0x8) > 0.0f) goto L5E;
            }
            ((sead::Vector3f*)((s32)b7c + 0xC))->setMul(*(sead::Vector3f*)b7c, height);
            copy<3>((void*)((s32)b7c + 32), (void*)((s32)b7c + 0xC));
            ((sead::Vector3f*)((s32)b7c + 0xC))->setSub(*(sead::Vector3f*)((s32)b7c + 0x2C), *(sead::Vector3f*)((s32)b7c + 32));
            f32 x35 = field<f32>(b7c, 0xC);
            f32 x36 = field<f32>(b7c, 0x10);
            f32 x37 = field<f32>(b7c, 0x14);
            if (!(__builtin_sqrtf(x35 * x35 + x36 * x36 + x37 * x37) > mHoleRadius)) {
                sead::Vector3f* vector3f3 = &al::getTrans(mKickStone);
                f32 x38 = vector3f3->x;
                f32 y2 = vector3f3->y;
                mTrans.z = vector3f3->z;
                mTrans.x = x38;
                mTrans.y = y2;
                mRadius = radius;
                mStartTrans = mTrans;
                mHoleTrans.x = field<f32>(b7c, 0x38);
                mHoleTrans.y = field<f32>(b7c, 0x3C);
                mHoleTrans.z = field<f32>(b7c, 0x40);
                mHoleUp.x = field<f32>(b7c, 0x0);
                mHoleUp.y = field<f32>(b7c, 0x4);
                mHoleUp.z = field<f32>(b7c, 0x8);
                al::setNerve((al::LiveActor*)this, &sKickStoneStateHoleNrvFall);
                return true;
            }
        }
    L5E:;
        v = false;
    }
    return v;
}

bool al::sendMsg36(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x36, sender, receiver);
}

sead::Vector3f& al::getCollidedFloorPos(al::LiveActor* actor)
{
    return actor->mCollider->mFloorHitInfo.mHitPosition;
}

s32 al::sendMsgKickStoneAttack(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x28, a2, a1);
}

f32 al::getRandom(f32 max)
{
    return sGlobalRandom->getF32() * max;
}

bool rp::tryBoundFireBall(al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f dir;
    sead::Vector3f vector2;
    sead::Vector3f hitPos;
    sead::Vector3f vector;
    bool v = rp::isSensorPlayerFireBall(other);
    if (v) {
        vector.setSub(other->mPosition, self->mPosition);
        f32 y = vector.y;
        f32 z = vector.z;
        dir.x = vector.x;
        dir.y = y;
        dir.z = z;
        sead::Vector3f* vector3f = &al::getActorVelocity(other);
        if (vector3f->x * dir.x + vector3f->y * dir.y + vector3f->z * dir.z > 0.0f) {
            v = false;
        } else {
            if (al::normalizeOrZero(&dir)) {
                sead::Vector3f* vector3f2 = &al::getActorVelocity(other);
                f32 x17 = vector3f2->x;
                f32 y2 = vector3f2->y;
                dir.z = vector3f2->z;
                dir.x = x17;
                dir.y = y2;
                if (al::normalizeOrZero(&dir)) {
                    dir.x = 0.0f;
                    dir.y = 0.0f;
                    dir.z = 1.0f;
                }
            }
            vector3.setMul(dir, self->mRadius);
            vector2 = vector3;
            vector4.setAdd(self->mPosition, vector2);
            hitPos = vector4;
            rp::boundFireBall(other->mParentActor, hitPos, dir);
            v = true;
        }
    }
    return v;
}

s32 al::sendMsgKickKouraBreak(al::HitSensor* a1, al::HitSensor* a2)
{
    al::LiveActor* parentActor = a1->mParentActor;
    return parentActor->receiveMsg(0x25, a2, a1);
}

void rp::startItemAppearSe(ItemType itemType, al::LiveActor* actor)
{
    s32 string[3];
    sead::SafeString* safeString;
    al::IUseAudioKeeper* iUseAudioKeeper;
    switch (itemType) {
    case cItemType_OneUp: case cItemType_OneUpFast: case cItemType_KinokoSuper: case cItemType_KinokoSuperFast: case cItemType_FireFlower: case cItemType_FireFlowerForce: case cItemType_SuperLeaf: case cItemType_SuperLeafForce: case cItemType_SuperLeafNormal: case cItemType_SuperLeafSpecial: case cItemType_BoomerangFlower: case cItemType_BoomerangFlowerForce: case cItemType_SuperStar: case cItemType_PatapataWing: case cItemType_AssistItem:
        safeString = ((sead::SafeString*)string);
        new (((sead::SafeString*)string)) sead::SafeString("SeSyItemAppearLight");
        if (actor) goto L29;
        break;
    case cItemType_Poison: case cItemType_PoisonFast:
        safeString = ((sead::SafeString*)string);
        new (((sead::SafeString*)string)) sead::SafeString("SeSyKinokoPoisonAppear");
        if (actor) goto L29;
        break;
    case cItemType_Propeller:
        safeString = ((sead::SafeString*)string);
        new (((sead::SafeString*)string)) sead::SafeString("SeSyPropellerBlockAppear");
        if (actor) goto L29;
        break;
    case cItemType_None: case cItemType_Coin: case cItemType_Coin10: case cItemType_CoinRandom10: case cItemType_CoinInfinity: case cItemType_PopCoin: case cItemType_PopCoin3: case cItemType_PopCoin5: case cItemType_PopCoin5High: case cItemType_PopCoin10: case cItemType_PopCoinRandom5: default:
        return;
    }
    iUseAudioKeeper = NULL;
    goto L2C;
L29:;
    iUseAudioKeeper = &((al::IUseAudioKeeper&)*actor);
L2C:;
    al::startSeByName(iUseAudioKeeper, *safeString);
}

sead::Vector3f& al::getCollidedCeilingNormal(al::LiveActor* actor)
{
    return actor->mCollider->mCeilingHitInfo.mTriangle.getFaceNormal();
}

bool KickStone::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isNerve(this, &sKickStoneNrvBury)) {
        if (!al::isNerve(this, &sKickStoneNrvHole)) {
            if (!al::isNerve(this, &sKickStoneNrvSink)) {
                if (al::isMsgPlayerFireBallAttack(msg)) {
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    rp::tryBoundFireBall(other, self);
                }
                if ((mPushInvalidTimer == 0 && al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 10.0f)) || tryKick(msg, other, self)) return true;
                if (al::isMsg9(msg)) goto L38;
                return false;
            }
            if (al::isMsgPlayerFireBallAttack(msg)) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                rp::tryBoundFireBall(other, self);
            }
            if (!al::isMsgPlayerBoomerangReflect(msg)) return false;
        } else {
            if (al::isMsgPlayerFireBallAttack(msg)) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                rp::tryBoundFireBall(other, self);
            }
            if (!al::isMsgPlayerBoomerangReflect(msg)) return false;
        }
        rp::startHitReactionAttackerByMsg(msg, self, other);
        return true;
    }
    if (al::isMsg41(msg) && !mIsBuried && mPushInvalidTimer == 0 && al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 10.0f)) {
        mIsPushed = true;
        return true;
    }
    if (al::isMsgPlayerFireBallAttack(msg)) {
        rp::startHitReactionAttackerByMsg(msg, self, other);
        rp::tryBoundFireBall(other, self);
    }
    if (tryKick(msg, other, self)) return true;
    if (al::isMsg9(msg)) goto L38;
    return false;
L38:;
    breakStone();
    return true;
}

bool KickStone::tryKick(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v;
    if (!al::isMsgPlayerKick(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) {
        v = al::isMsgKickKouraAttack(msg);
        if (!v) return v;
    }
    if (mKickInterval != 0) {
        v = false;
    } else {
        kick(other, self, al::isMsgPlayerKick(msg) ^ 1);
        mKickNum++;
        al::startNerveAction(this, "Kick");
        al::startHitReaction(this, "\203\114\203\142\203\116" /* キック */);
        rp::startHitReactionBlowHitByMsg(msg, this, other, self);
        rp::startHitReactionAttackerByMsg(msg, self, other);
        mIsKicked = true;
        mKickInterval = 0xA;
        v = true;
    }
    return v;
}

void KickStone::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if ((!al::isNerve(this, &sKickStoneNrvKick) && !al::isNerve(this, &sKickStoneNrvWait)) || !mStateHole->tryStart(self, other)) {
        if ((!al::isNerve(this, &sKickStoneNrvKick) || !mIsKicked || al::sendMsgKickStoneAttack(other, self) == 0) && !al::isNerve(this, &sKickStoneNrvSink) && !al::isNerve(this, &sKickStoneNrvHole)) al::sendMsg41(other, self);
    } else {
        al::offCollide(this);
        al::invalidateClipping(this);
        al::setVelocityZero(this);
        mAngularVelocity.x = 0.0f;
        mAngularVelocity.y = 0.0f;
        mAngularVelocity.z = 0.0f;
        al::startNerveAction(this, "Hole");
        al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*this), "SeOjKickStoneBound", 0.85f, 0.7f);
    }
}

void KickStone::breakStone()
{
    sead::Vector3f* vector3f = al::getVelocityPtr(this);
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    sead::Quatf* quatf = al::getQuatPtr(this);
    f32 x9 = flt((s32)data_00430504);
    f32 x10 = data_00430508;
    f32 x11 = flt((s32)data_0043050C);
    quatf->x = sead::Quatf::unit.x;
    quatf->y = x9;
    quatf->z = x10;
    quatf->w = x11;
    al::validateClipping(this);
    rp::appearBreakModel(mBreakModel);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    rp::appearItemPopUpAbove(mItemType, this, *vector3f2, sead::Quatf::unit);
    rp::startItemAppearSe(mItemType, this);
    al::startHitReaction(this, "\211\363\202\352" /* 壊れ */);
    kill();
}

void KickStone::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector;
    s32 isBury[3];
    al::initNerveAction(this, "Bury", &sKickStoneNerveActionCollector, 1);
    KickStoneStateHole* stateHole = new KickStoneStateHole(this);
    mStateHole = stateHole;
    al::initNerveState(this, (al::NerveStateBase*)stateHole, &sKickStoneNrvHole, "state:Hole");
    al::initActorWithArchiveName(this, info, getArchiveName(), NULL);
    field<u8>(isBury, 0x0) = 1;
    bool v8 = al::tryGetArg0((bool*)isBury, info);
    if ((v8 & field<s8>(isBury, 0x0)) == 0) {
        sead::Vector3f* vector3f = al::getTransPtr(this);
        f32 radius = al::getColliderRadius(this);
        vector.x = 0.0f;
        vector.y = radius;
        vector.z = 0.0f;
        vector3f->setAdd(*vector3f, vector);
        mIsBuried = false;
    }
    if (al::isPlaced(info)) mItemType = rp::initItemByObjectName(this, info, getArchiveName());
    rp::initItemOneUp(this, info, 1);
    void* breakModel = operator new(0x70);
    void* p3 = breakModel;
    if (p3) {
        new (p3) al::BreakModel(this, "\203\114\203\142\203\116\217\254\220\316\211\363\202\352\203\202\203\146\203\213" /* キック小石壊れモデル */, getBreakModelName(), NULL, "Break");
        breakModel = p3;
    }
    mBreakModel = (al::BreakModel*)breakModel;
    vcall<void>(breakModel, 0x4, (s32)&info);
    if (mIsBuried) {
        mTrace = new al::LiveActor("\203\114\203\142\203\116\217\254\220\316\202\314\224\262\202\257\220\325" /* キック小石の抜け跡 */);
        al::initActorWithArchiveName(mTrace, info, "KickStoneTrace", NULL);
        al::LiveActor* trace = mTrace;
        trace->makeActorDead();
    }
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "Land", &mGroundPos);
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "Wait", &mGroundPos);
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    makeActorAppeared();
}

void KickStone::kick(al::HitSensor* other, al::HitSensor* self, bool isWeak)
{
    sead::Vector3f diff5;
    sead::Vector3f diff4;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f diff3;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f diff2;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f kickDir;
    sead::Vector3f otherVelocity;
    sead::Vector3f addVelocity;
    sead::Vector3f diff;
    sead::Vector3f kickVelocity;
    sead::Vector3f rotateAxis;
    sead::Vector3f vector;
    f32 upSpeed = !isWeak ? 48.0f : (mKickNum == 0 && mIsBuried ? 70.0f : 60.0f);
    diff.setSub(self->mPosition, other->mPosition);
    f32 x6 = diff.x;
    f32 y = diff.y;
    f32 z = diff.z;
    kickDir.x = x6;
    kickDir.y = y;
    kickDir.z = z;
    al::verticalizeVec(&kickDir, sKickStoneUpDir, kickDir);
    bool v = al::normalizeOrZero(&kickDir);
    if (v) al::calcFrontDir(&kickDir, this);
    sead::Vector3f* vector3f = &al::getVelocity(other->mParentActor);
    f32 x23 = vector3f->x;
    f32 y2 = vector3f->y;
    f32 z2 = vector3f->z;
    otherVelocity.z = z2;
    otherVelocity.x = x23;
    otherVelocity.y = y2;
    f32 otherSpeed = x23 * kickDir.x + y2 * kickDir.y + z2 * kickDir.z;
    if (!isWeak) {
        if (otherSpeed >= 14.0f) {
            diff2.setMul(kickDir, 20.0f + (otherSpeed - 14.0f) * 10.0f * 0.125f);
            kickVelocity = diff2;
        } else {
            vector.setMul(kickDir, 20.0f);
            diff3 = vector;
            vector3.setMul(diff3, 0.5f + otherSpeed * 0.5f * 0.071428575f);
            kickVelocity = vector3;
        }
    } else {
        diff4.setMul(kickDir, 4.0f);
        kickVelocity = diff4;
    }
    sead::Vector3f* vector3f2 = &al::getVelocity(this);
    if (!(vector3f2->x * sKickStoneUpDir.x + vector3f2->y * sKickStoneUpDir.y + vector3f2->z * sKickStoneUpDir.z > 0.0f)) {
        sead::Vector3f* vector3f3 = al::getVelocityPtr(this);
        vector3f3->x = 0.0f;
        vector3f3->y = 0.0f;
        vector3f3->z = 0.0f;
    } else {
        sead::Vector3f* vector3f4 = al::getVelocityPtr(this);
        al::parallelizeVec(vector3f4, sKickStoneUpDir, *vector3f4);
    }
    sead::Vector3f* vector3f5 = al::getVelocityPtr(this);
    vector5.setMul(sKickStoneUpDir, upSpeed);
    vector2 = vector5;
    vector7.setAdd(kickVelocity, vector2);
    addVelocity = vector7;
    vector3f5->setAdd(*vector3f5, addVelocity);
    vector4.x = -x6;
    vector4.y = -y;
    vector4.z = -z;
    crossProduct(&rotateAxis, &vector4, &otherVelocity);
    diff5.setMul(rotateAxis, 0.0003f);
    vector6 = diff5;
    mAngularVelocity.setAdd(mAngularVelocity, vector6);
    if (mKickNum == 0 && mIsBuried) {
        sead::Vector3f* vector3f6 = &al::getTrans(this);
        al::setTrans(mTrace, *vector3f6);
        f32 rotateY = al::getRandom(360.0f);
        al::setRotateY(mTrace, rotateY);
        al::LiveActor* trace = mTrace;
        trace->makeActorAppeared();
        al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*this));
        mPushInvalidTimer = 0xA;
    }
}

void KickStone::appear()
{
    mKickNum = 0;
    mKickInterval = 0;
    mAngularVelocity.x = 0.0f;
    mAngularVelocity.y = 0.0f;
    mAngularVelocity.z = 0.0f;
    al::onCollide(this);
    al::validateClipping(this);
    al::startNerveAction(this, "Bury");
    mIsPushed = false;
    al::LiveActor::appear();
}

void KickStone::control()
{
    sead::Quatf spin;
    f32 w;
    if (al::isNerve(this, &sKickStoneNrvKick)) {
        f32 x5 = mAngularVelocity.x;
        f32 y = mAngularVelocity.y;
        f32 z = mAngularVelocity.z;
        spin.w = 0.0f;
        spin.x = x5;
        spin.y = y;
        spin.z = z;
        multiplyQuat(&spin, &spin, &al::getQuat(this));
        f32 x14 = spin.w * 0.5f;
        f32 spin2 = spin.x * 0.5f;
        f32 x16 = spin.y * 0.5f;
        f32 x17 = spin.z * 0.5f;
        sead::Quatf* quatf = al::getQuatPtr(this);
        quatf->w += x14;
        quatf->x += spin2;
        quatf->y += x16;
        quatf->z += x17;
        sead::Quatf* quatf2 = &al::getQuat(this);
        w = quatf2->w;
        f32 x26 = quatf2->x;
        f32 y2 = quatf2->y;
        f32 z2 = quatf2->z;
        if (__builtin_sqrtf(w * w + x26 * x26 + y2 * y2 + z2 * z2) > 0.001f) {
            sead::Quatf* quatf3 = al::getQuatPtr(this);
            f32 w2 = quatf3->w;
            f32 x31 = quatf3->x;
            f32 y3 = quatf3->y;
            f32 z3 = quatf3->z;
            f32 length = __builtin_sqrtf(w2 * w2 + x31 * x31 + y3 * y3 + z3 * z3);
            if (length > 0.0f) {
                f32 invLength = 1.0f / length;
                quatf3->w = w2 * invLength;
                quatf3->z = z3 * invLength;
                quatf3->x = x31 * invLength;
                quatf3->y = y3 * invLength;
            }
        } else {
            sead::Quatf* quatf4 = al::getQuatPtr(this);
            f32 x38 = sead::Quatf::unit.x;
            f32 s_00430504 = flt((s32)data_00430504);
            f32 x39 = data_00430508;
            quatf4->w = flt((s32)data_0043050C);
            quatf4->x = x38;
            quatf4->y = s_00430504;
            quatf4->z = x39;
        }
    }
    s32 kickInterval = mKickInterval;
    if (kickInterval != 0) mKickInterval = kickInterval - 1;
    s32 pushInvalidTimer = mPushInvalidTimer;
    if (pushInvalidTimer != 0) mPushInvalidTimer = pushInvalidTimer - 1;
}

void KickStoneNrvBury::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f sinkVelocity;
    sead::Vector3f velocityH;
    sead::Vector3f vector;
    KickStone* host = (KickStone*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateClipping(host);
        al::startVisAnim(host, "Level");
        al::setVisAnimFrame(host, 0.0f);
        al::setVisAnimFrameRate(host, 0.0f);
    }
    if (!host->mIsPushed) {
        sead::Vector3f* vector3f = al::getVelocityPtr(host);
        vector3f->x = 0.0f;
        vector3f->y = 0.0f;
        vector3f->z = 0.0f;
        return;
    }
    al::verticalizeVec(&velocityH, sKickStoneUpDir, al::getVelocity(host));
    velocityH.setMul(velocityH, 0.9f);
    sead::Vector3f* vector3f2 = al::getVelocityPtr(host);
    vector.setMul(sKickStoneUpDir, -5.0f);
    sinkVelocity = vector;
    vector2.setAdd(sinkVelocity, velocityH);
    *vector3f2 = vector2;
    if (!al::isCollidedGround(host)) al::startNerveAction(host, "Kick");
}

void KickStoneNrvKick::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* vector3f5;
    f32 y3;
    f32 z3;
    f32 y;
    f32 z;
    KickStone* host = (KickStone*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) al::invalidateClipping(host);
    bool v5 = al::isInDeathArea(al::getTrans(host));
    if (v5) {
        sead::Vector3f* vector3f19 = al::getVelocityPtr(host);
        vector3f19->x = 0.0f;
        vector3f19->y = 0.0f;
        vector3f19->z = 0.0f;
        sead::Quatf* quatf = al::getQuatPtr(host);
        f32 x191 = sead::Quatf::unit.x;
        f32 s_00430504 = flt((s32)data_00430504);
        f32 x192 = data_00430508;
        quatf->w = flt((s32)data_0043050C);
        quatf->x = x191;
        quatf->y = s_00430504;
        quatf->z = x192;
        al::validateClipping(host);
        al::hideShadow(host);
        rp::appearBreakModel(host->mBreakModel);
        host->kill();
        return;
    }
    sead::Vector3f* vector3f = &al::getVelocity(host);
    if (vector3f->y < 0.0f) {
        sead::Vector3f* vector3f2 = &al::getVelocity(host);
        f32 x21 = vector3f2->x;
        y = vector3f2->y;
        z = vector3f2->z;
        if (x21 * x21 + y * y + z * z > 2500.0f) {
            sead::Vector3f* vector3f3 = al::getVelocityPtr(host);
            f32 x26 = vector3f3->x;
            f32 y2 = vector3f3->y;
            f32 z2 = vector3f3->z;
            f32 speed = __builtin_sqrtf(x26 * x26 + y2 * y2 + z2 * z2);
            if (speed > 0.0f) {
                f32 speedRate = 50.0f / speed;
                vector3f3->x = x26 * speedRate;
                vector3f3->y = y2 * speedRate;
                vector3f3->z = z2 * speedRate;
            }
        }
    }
    bool v10 = al::isCollidedGround(host);
    if (v10) {
        sead::Vector3f* vector3f4 = &al::getVelocity(host);
        if (vector3f4->x * sKickStoneUpDir.x + vector3f4->y * sKickStoneUpDir.y + vector3f4->z * sKickStoneUpDir.z <= 0.0f) {
            sead::Vector3f* floorPos = &al::getCollidedFloorPos(host);
            host->mGroundPos.x = floorPos->x;
            host->mGroundPos.y = floorPos->y;
            host->mGroundPos.z = floorPos->z;
            bool v13 = rp::isCollidedFloorCode2(host);
            if (v13 || rp::isCollidedFloorCode3(host)) {
                al::offCollide(host);
                host->mAngularVelocity.x = 0.0f;
                host->mAngularVelocity.y = 0.0f;
                host->mAngularVelocity.z = 0.0f;
                sead::Vector3f* vector3f18 = al::getVelocityPtr(host);
                vector3f18->x = 0.0f;
                vector3f18->y = 0.0f;
                vector3f18->z = 0.0f;
                al::startNerveAction(host, "Sink");
                return;
            }
            s32 kickNumMax = host->getKickNumMax();
            s32 kickNum = host->mKickNum;
            if ((u32)kickNumMax <= (u32)kickNum) {
                host->breakStone();
                return;
            }
            f32 crackFrame = (f32)(u32)kickNum;
            if (1.0f > crackFrame) {
                crackFrame = 1.0f;
            } else if (crackFrame > 2.0f) {
                crackFrame = 2.0f;
            }
            al::setVisAnimFrame(host, crackFrame);
            al::setVisAnimFrameRate(host, 0.0f);
            sead::Vector3f* vector3f7 = &al::getVelocity(host);
            f32 upSpeed = sKickStoneUpDir.x * vector3f7->x + sKickStoneUpDir.y * vector3f7->y + sKickStoneUpDir.z * vector3f7->z;
            sead::Vector3f* vector3f8 = al::getVelocityPtr(host);
            vector5.setMul(sKickStoneUpDir, upSpeed);
            f32 y4 = vector5.y;
            f32 z4 = vector5.z;
            vector4.x = vector5.x;
            vector4.y = y4;
            vector4.z = z4;
            vector3f8->setSub(*vector3f8, vector4);
            sead::Vector3f* vector3f9 = al::getVelocityPtr(host);
            vector3f9->setMul(*vector3f9, 0.3f);
            f32 boundSpeed = upSpeed * 0.3f;
            s32 v22 = boundSpeed > 0.0f ? bits(boundSpeed) : bits(-boundSpeed);
            if (v22 <= 0x40A00000) {
                sead::Vector3f* vector3f10 = al::getVelocityPtr(host);
                vector3f10->x = 0.0f;
                vector3f10->y = 0.0f;
                vector3f10->z = 0.0f;
                al::startNerveAction(host, "Wait");
                return;
            }
            f32 x89 = boundSpeed;
            if (!(boundSpeed > 0.0f)) x89 = -x89;
            f32 boundVolume = x89 * 0.06666667f;
            if (boundVolume < 0.0f) {
                boundVolume = 0.0f;
            } else if (boundVolume > 1.2f) {
                boundVolume = 1.2f;
            }
            f32 boundPitch = 0.8f + (!(boundSpeed > 0.0f) ? -boundSpeed : boundSpeed) * 0.02f;
            if (boundPitch < 0.8f) {
                boundPitch = 0.8f;
            } else if (boundPitch > 1.2f) {
                boundPitch = 1.2f;
            }
            al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjKickStoneBound", boundVolume, boundPitch);
            sead::Vector3f* vector3f11 = al::getVelocityPtr(host);
            vector.setMul(sKickStoneUpDir, boundSpeed);
            f32 y5 = vector.y;
            f32 z5 = vector.z;
            vector7.x = vector.x;
            vector7.y = y5;
            vector7.z = z5;
            vector3f11->setSub(*vector3f11, vector7);
            host->mAngularVelocity.setMul(host->mAngularVelocity, 0.2f);
            al::startHitReaction(host, "\222\205\222\156" /* 着地 */);
            goto L13B;
        }
    }
    vector3f5 = al::getVelocityPtr(host);
    vector2.setMul(sKickStoneUpDir, -5.0f);
    y3 = vector2.y;
    z3 = vector2.z;
    vector3.x = vector2.x;
    vector3.y = y3;
    vector3.z = z3;
    vector3f5->setAdd(*vector3f5, vector3);
L13B:;
    bool v30 = al::isCollidedWallVelocity(host);
    if (v30) {
        sead::Vector3f* wallNormal = al::getCollidedWallNormal(host);
        sead::Vector3f* vector3f13 = &al::getVelocity(host);
        f32 wallSpeed = (wallNormal->x * vector3f13->x + wallNormal->y * vector3f13->y + wallNormal->z * vector3f13->z) * 1.3f;
        sead::Vector3f* vector3f14 = al::getVelocityPtr(host);
        vector6.setMul(*wallNormal, wallSpeed);
        f32 y6 = vector6.y;
        f32 z6 = vector6.z;
        vector9.x = vector6.x;
        vector9.y = y6;
        vector9.z = z6;
        vector3f14->setSub(*vector3f14, vector9);
        al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjKickStoneBound", 0.7f, 1.0f);
    }
    bool v35 = al::isCollidedCeilingVelocity(host);
    if (v35) {
        sead::Vector3f* ceilingNormal = &al::getCollidedCeilingNormal(host);
        sead::Vector3f* vector3f16 = &al::getVelocity(host);
        f32 ceilingSpeed = (ceilingNormal->x * vector3f16->x + ceilingNormal->y * vector3f16->y + ceilingNormal->z * vector3f16->z) * 1.3f;
        sead::Vector3f* vector3f17 = al::getVelocityPtr(host);
        vector8.setMul(*ceilingNormal, ceilingSpeed);
        f32 y7 = vector8.y;
        f32 z7 = vector8.z;
        vector10.x = vector8.x;
        vector10.y = y7;
        vector10.z = z7;
        vector3f17->setSub(*vector3f17, vector10);
        al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjKickStoneBound", 0.7f, 1.0f);
    }
    f32 x162 = host->mAngularVelocity.x;
    f32 y8 = host->mAngularVelocity.y;
    f32 z8 = host->mAngularVelocity.z;
    f32 rotateSpeed = __builtin_sqrtf(x162 * x162 + y8 * y8 + z8 * z8);
    f32 rotateVolume = rotateSpeed * 2.5f;
    if (rotateVolume < 0.05f) {
        rotateVolume = 0.05f;
    } else if (rotateVolume > 1.4f) {
        rotateVolume = 1.4f;
    }
    f32 x165 = 0.2f + rotateSpeed * 1.6f;
    if (x165 < 0.1f) {
        x165 = 0.1f;
    } else if (x165 > 1.6f) {
        x165 = 1.6f;
    }
    f32 rotatePitch = x165;
    if (rotateVolume >= 0.2f) al::holdSeByNameWithVolumePitch(&((al::IUseAudioKeeper&)*host), "SeOjLvKickStoneRotate", rotateVolume, rotatePitch);
}

KickStone::KickStone(const char* name)
    : al::MapObjActor(name)
{
    f32 x;
    mItemType = cItemType_None;
    mKickNum = 0;
    mKickInterval = 0;
    mBreakModel = NULL;
    mStateHole = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mAngularVelocity.x = sead::Vector3f::zero.x;
    mAngularVelocity.y = y;
    mAngularVelocity.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mGroundPos.x = sead::Vector3f::zero.x;
    mGroundPos.y = y2;
    mGroundPos.z = z2;
    mIsBuried = true;
    mIsPushed = false;
    mIsKicked = false;
    mPushInvalidTimer = 0;
}

const char* KickStoneNrvBury::vf08()
{
    return "Bury";
}

const char* KickStoneNrvHole::vf08()
{
    return "Hole";
}

void KickStoneNrvHole::execute(al::NerveKeeper* a1)
{
    KickStone* host = (KickStone*)a1->mHost;
    if (al::updateNerveState(host)) {
        rp::appearOneUpPopUp(host, al::getTrans(host), sead::Quatf::unit);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjKickStoneBreakAtHole");
        al::startHitReaction(host, "1UP\203\114\203\155\203\122\217\157\214\273" /* 1UPキノコ出現 */);
        host->kill();
    }
}

const char* KickStoneNrvKick::vf08()
{
    return "Kick";
}

const char* KickStoneNrvSink::vf08()
{
    return "Sink";
}

void KickStoneNrvSink::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    KickStone* host = (KickStone*)a1->mHost;
    sead::Vector3f* vector3f = al::getTransPtr(host);
    vector.setMul(sKickStoneUpDir, 5.0f);
    vector2 = vector;
    vector3f->setSub(*vector3f, vector2);
    if (al::isGreaterEqualStep(host, 0x1E)) host->kill();
}

const char* KickStoneNrvWait::vf08()
{
    return "Wait";
}

void KickStoneNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    KickStone* host = (KickStone*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateClipping(host);
        host->mAngularVelocity.x = 0.0f;
        host->mAngularVelocity.y = 0.0f;
        host->mAngularVelocity.z = 0.0f;
    }
    al::verticalizeVec(&vector, sKickStoneUpDir, al::getVelocity(host));
    vector.setMul(vector, 0.9f);
    sead::Vector3f* vector3f = al::getVelocityPtr(host);
    vector2.setMul(sKickStoneUpDir, -5.0f);
    vector3 = vector2;
    vector4.setAdd(vector3, vector);
    y = vector4.y;
    z = vector4.z;
    vector3f->x = vector4.x;
    vector3f->y = y;
    vector3f->z = z;
    if (!al::isOnGround(host, 2)) al::startNerveAction(host, "Kick");
}

const char* KoopaCollapseStepNrvFall::vf08()
{
    return "Fall";
}

void KoopaCollapseStepNrvFall::execute(al::NerveKeeper* a1)
{
    KoopaCollapseStep* host = (KoopaCollapseStep*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "Fall");
    f32* p = &al::getTransPtr(host)->y;
    *p -= 25.0f;
    if (!al::isGreaterStep(host, host->mFallFrame)) return;
    al::startNerveAction(host, "Sink");
}

const char* KoopaCollapseStepNrvWait::vf08()
{
    return "Wait";
}

void KoopaCollapseStepNrvWait::execute(al::NerveKeeper* a1)
{
    KoopaCollapseStep* host = (KoopaCollapseStep*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
    al::validateClipping(host);
}

const char* KickStone::getArchiveName()
{
    return "KickStone";
}

s32 KickStone::getKickNumMax()
{
    return 1;
}

const char* KickStone::getBreakModelName()
{
    return "KickStoneBreak";
}
