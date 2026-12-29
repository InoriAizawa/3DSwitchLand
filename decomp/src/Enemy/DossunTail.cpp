#include "Enemy/DossunTailParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/DossunTail.hpp"
#include "Enemy/DossunTrace.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearOnSpot.hpp"
#include "Item/ItemType.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nerve/DossunTailNrvFall.hpp"
#include "Library/Nerve/DossunTailNrvFallSign.hpp"
#include "Library/Nerve/DossunTailNrvJump.hpp"
#include "Library/Nerve/DossunTailNrvJumpSign.hpp"
#include "Library/Nerve/DossunTailNrvLand.hpp"
#include "Library/Nerve/DossunTailNrvTurn.hpp"
#include "Library/Nerve/DossunTailNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailPoint.hpp"
#include "Library/Rail/RailRiderIsReachedGoal.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool DossunTail::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mFlags.mIsDead) {
        if (al::isMsgPlayerInvincibleTouch(msg) || (al::isMsgPlayerInvincibleAttack(msg) && al::isSensorName(self, "TailBody")) || (al::isMsgPlayerInvincibleAttack(msg) && isSensorBesideBody(other)) || al::isMsg8(msg) || (al::isMsgPlayerStatueTouch(msg) && isSensorUnderBody(other) && !al::isVelocitySlow(this, 10.0f) && !al::isNerve(this, &sDossunTailNrvWait) && !al::isNerve(this, &sDossunTailNrvJumpSign) && !al::isNerve(this, &sDossunTailNrvJump) && !al::isNerve(this, &sDossunTailNrvFallSign) && !al::isNerve(this, &sDossunTailNrvLand) && !al::isNerve(this, &sDossunTailNrvTurn))) {
            if (al::isMsgPlayerInvincibleTouch(msg)) rp::addPlayerInvincibleCombo(other, self);
            breakByMsg(msg, other, self);
        } else {
            if (!al::isSensorName(self, "TailBody")) return false;
            if ((rp::isMsgItemGet(msg) || al::isMsgPlayerBoomerangReflect(msg) || al::isMsgPlayerTailAttack(msg) || al::isMsgPlayerFireBallAttack(msg)) && !al::isSklAnimPlaying(mTail, "ReactionHit", 0)) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                if (al::isMsgPlayerBoomerangReflect(msg) || al::isMsgPlayerTailAttack(msg)) rp::startHitReactionBlowHitByMsg(msg, mTail, self, other);
                al::tryStartAction(mTail, "ReactionHit");
                return true;
            }
            if ((!rp::isMsgPlayerTrample(msg, other, self) && !rp::isMsgTrample7Or10(msg)) || al::isSklAnimPlaying(mTail, "ReactionPress", 0)) return false;
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::startHitReactionPressDown(mTail);
            al::tryStartAction(mTail, "ReactionPress");
        }
        return true;
    }
    return false;
}

void DossunTail::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f toOther;
    if (!mFlags.mIsDead) {
        if (isSensorBesideBody(other) && (al::isSensorName(self, "Push1") || al::isSensorName(self, "Push2"))) al::sendMsg42(other, self);
        if (al::isSensorName(self, "TailAttack")) {
            if (al::isSklAnimPlaying(mTail, "ReactionHit", 0)) return;
            if (!al::isNerve(this, &sDossunTailNrvFall) && (!al::isNerve(this, &sDossunTailNrvLand) || !al::isLessStep(this, 5))) {
                al::sendMsg41(other, self);
                return;
            }
            f32 x29 = other->mPosition.x;
            f32 y = other->mPosition.y;
            toOther.z = other->mPosition.z;
            toOther.x = x29;
            toOther.y = y;
            toOther.setSub(toOther, self->mPosition);
            if (al::normalizeOrZero(&toOther)) return;
            sead::Vector3f* gravity = &al::getGravity(this);
            if (gravity->x * toOther.x + gravity->y * toOther.y + gravity->z * toOther.z > 0.34202015f && al::sendMsgEnemyAttack(other, self)) return;
        }
        if (al::isSensorName(self, "Attack") && isSensorUnderBody(other) && !al::isVelocitySlow(this, 10.0f) && !al::isNerve(this, &sDossunTailNrvWait) && !al::isNerve(this, &sDossunTailNrvJumpSign) && !al::isNerve(this, &sDossunTailNrvJump) && !al::isNerve(this, &sDossunTailNrvFallSign) && !al::isNerve(this, &sDossunTailNrvLand) && !al::isNerve(this, &sDossunTailNrvTurn)) al::sendMsgEnemyAttack(other, self);
    }
}

void DossunTail::breakByMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f itemTrans;
    sead::Quatf itemQuat;
    sead::Vector3f traceTrans;
    sead::Vector3f coinTrans;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    rp::startHitReactionAttackerByMsg(msg, self, other);
    al::startHitReactionBreak(this);
    al::BreakModel* breakModel = mBreakModel;
    breakModel->appear();
    sead::Vector3f* railPos = &al::getRailPos(this);
    traceTrans.x = railPos->x;
    traceTrans.y = railPos->y;
    traceTrans.z = railPos->z;
    al::setTrans(mTraceModel, traceTrans);
    DossunTrace* traceModel = mTraceModel;
    traceModel->appear();
    if (mItemType == cItemType_PopCoin3) {
        vector2.setAdd(al::getTrans(this), sDossunTailItemOffset);
        coinTrans = vector2;
        rp::appearCountUpCoinThreeAbove(this, coinTrans);
    } else {
        al::makeQuatFrontUp(&itemQuat, al::getFront(this), mUpDir);
        vector.setAdd(al::getTrans(this), sDossunTailItemOffset);
        itemTrans = vector;
        rp::appearItemOnSpot(mItemType, this, itemTrans, itemQuat);
    }
    kill();
}

void DossunTail::makeActorDead()
{
    al::LiveActor::makeActorDead();
    al::CollisionObj* roofCollision = mRoofCollision;
    roofCollision->makeActorDead();
}

void DossunTail::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::CollisionObj* roofCollision = mRoofCollision;
    roofCollision->makeActorAppeared();
}

void DossunTail::init(const al::ActorInitInfo& info)
{
    sead::Vector3f railStart;
    al::initActorWithArchiveName(this, info, "DossunTailBody", NULL);
    al::initNerve(this, &sDossunTailNrvWait, 0);
    al::tryGetArg0(&mMoveSpeed, info);
    al::tryGetArg1(&unk64, info);
    if (al::tryGetArg2((s32*)&mItemType, info)) {
        ItemType itemType = mItemType;
        s32 fixedItemType = 6;
        if (itemType != cItemType_None) {
            if (itemType == cItemType_Coin) {
                fixedItemType = 0x12;
            } else if (itemType == cItemType_Coin10) {
                fixedItemType = 0x14;
            }
        }
        mItemType = (ItemType)fixedItemType;
    }
    void* roofCollision = operator new(0x60);
    void* p2 = roofCollision;
    if (p2) {
        sead::Matrix34f* dossunMtx = al::getJointMtxPtr(this, "Dossun");
        new (p2) al::CollisionObj(this, info, "DossunTailRoof", al::getHitSensor(this, "Collision"), dossunMtx);
        roofCollision = p2;
    }
    mRoofCollision = (al::CollisionObj*)roofCollision;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)roofCollision, info);
    mTail = al::getSubActor(this, "\202\265\202\301\202\333\203\150\203\142\203\130\203\223\202\314\202\265\202\301\202\333" /* しっぽドッスンのしっぽ */);
    al::BreakModel* breakModel = new al::BreakModel(this, "\203\150\203\142\203\130\203\223(\211\363\202\352\203\202\203\146\203\213)" /* ドッスン(壊れモデル) */, "DossunTailBreak", NULL, "Break");
    mBreakModel = breakModel;
    vcall<void>(breakModel, 0x4, (s32)&info);
    DossunTrace* traceModel = new DossunTrace("\203\150\203\142\203\130\203\223(\211\363\202\352\220\325\203\202\203\146\203\213)" /* ドッスン(壊れ跡モデル) */, "DossunTailTrace");
    mTraceModel = traceModel;
    vcall<void>(traceModel, 0x4, (s32)&info);
    al::calcSideDir(&mSideDir, this);
    al::calcUpDir(&mUpDir, this);
    al::calcRailPointPos(&railStart, this, 0);
    al::getTransPtr(this)->x = railStart.x;
    al::getTransPtr(this)->z = railStart.z;
    mRailSectionIndex = al::getRailSectionIndex(this);
    al::calcJumpArcCoef(&mJumpQuadCoef, &mJumpLinearCoef, 400.0f, 400.0f);
    al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    ItemType itemType2 = mItemType;
    if (itemType2 == cItemType_PopCoin3) {
        rp::initItemCoin(this, info, 3);
    } else {
        rp::initItem(this, info, itemType2);
    }
    makeActorAppeared();
}

void DossunTail::control()
{
    if ((((al::isSklAnimPlaying(mTail, "ReactionHit", 0) || al::isSklAnimPlaying(mTail, "ReactionPress", 0)) && al::isActionEnd(mTail)) || (!al::isSklAnimPlaying(mTail, "ReactionHit", 0) && !al::isSklAnimPlaying(mTail, "ReactionPress", 0))) && !al::isSklAnimPlaying(mTail, al::getPlayingSklAnimName(this, 0), 0)) {
        const char* animName = al::getPlayingSklAnimName(this, 0);
        al::tryStartAction(mTail, animName);
        f32 animFrame = al::getSklAnimFrame(this, 0);
        al::setSklAnimFrame(mTail, 0, animFrame);
    }
    al::calcSideDir(&mSideDir, this);
    al::calcUpDir(&mUpDir, this);
}

void DossunTailNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f jumpTrans;
    sead::Vector3f shadowScale;
    sead::Vector3f fallTrans;
    sead::Vector3f vector;
    s32 sectionIndex;
    f32 y;
    f32 z;
    DossunTail* host = (DossunTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Jump");
    al::moveRailTurn(host, host->mMoveSpeed, 0.0f);
    al::syncRailTrans(host);
    if (al::isRailReachedGoal(host)) {
        sectionIndex = -1;
    } else {
        sectionIndex = al::getRailSectionIndex(host);
    }
    s32 railSectionIndex = host->mRailSectionIndex;
    if (railSectionIndex != sectionIndex) {
        if (railSectionIndex >= 0) {
            sead::Vector3f* trans2 = &al::getTrans(host);
            vector.setMul(sead::Vector3f::ey, 400.0f);
            y = vector.y;
            z = vector.z;
            vector6.x = vector.x;
            vector6.y = y;
            vector6.z = z;
            vector4.setAdd(*trans2, vector6);
            fallTrans = vector4;
            al::setTrans(host, fallTrans);
            al::setNerve(host, &sDossunTailNrvFallSign);
        }
        host->mRailSectionIndex = sectionIndex;
        return;
    }
    f32 sectionRate = al::calcRailSectionRate(host);
    f32 jumpHeight = host->mJumpQuadCoef * (sectionRate * sectionRate) + sectionRate * host->mJumpLinearCoef;
    sead::Vector3f* trans = &al::getTrans(host);
    vector2.setMul(sead::Vector3f::ey, jumpHeight);
    vector3 = vector2;
    vector5.setAdd(*trans, vector3);
    jumpTrans = vector5;
    al::setTrans(host, jumpTrans);
    f32 shadowRate = jumpHeight * 0.0025f;
    shadowScale.x = 1.0f;
    if (0.4f > shadowRate) shadowRate = 0.4f;
    shadowScale.y = shadowRate;
    shadowScale.z = 1.0f;
    al::setShadowSizeRateAll(host, shadowScale);
    sead::Vector3f* newTrans = &al::getTrans(host);
    host->mFallStartY = newTrans->y;
}

void DossunTailNrvTurn::execute(al::NerveKeeper* a1)
{
    ((DossunTail*)a1->mHost)->exeTurn();
}

DossunTail::DossunTail(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    unk64 = 0x1E;
    mRailSectionIndex = 0;
    mClippingTrans = *&sead::Vector3f::zero;
    mSideDir = *&sead::Vector3f::ex;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    f32 x5 = data_004305DC;
    mUpDir.x = sead::Vector3f::ey.x;
    mUpDir.y = s_001EBDCC;
    mUpDir.z = x5;
    mJumpQuadCoef = 0.0f;
    mJumpLinearCoef = 0.0f;
    mRoofCollision = NULL;
    mFallStartY = 0.0f;
    nn::math::MTX34Copy(&mCollisionMtx, &sIdentityMatrix34);
    mTail = NULL;
    mItemType = cItemType_PopCoin3;
    mTraceModel = NULL;
    mBreakModel = NULL;
}

f32 al::calcRailSectionRate(al::LiveActor* actor)
{
    f32 partDistance;
    f32 restDistance;
    al::RailKeeper* railKeeper = actor->mRailKeeper;
    f32 sectionLength = railKeeper->mRail->getIncludedSectionLength(&partDistance, &restDistance, railKeeper->mRailRider->mCoord);
    return (actor->mRailKeeper->mRailRider->mIsGoingToEnd ? partDistance : restDistance) / sectionLength;
}

f32 al::getSklAnimFrame(al::LiveActor* actor, s32 index)
{
    return actor->mModelKeeper->mModelCtr->mSklAnim->getAnimFrame(index);
}

bool DossunTail::isSensorBesideBody(al::HitSensor* sensor)
{
    sead::Vector3f offset;
    sead::Vector3f downDir;
    sead::Vector3f vector;
    s32 isBeside;
    vector.setSub(sensor->mPosition, al::getTrans(this));
    f32 x5 = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    offset.x = x5;
    offset.y = y;
    offset.z = z;
    f32 x6 = mUpDir.x;
    f32 y2 = mUpDir.y;
    f32 z2 = mUpDir.z;
    f32 downDistance = -(z2 * z + (x6 * x5 + y2 * y));
    if (downDistance >= -330.0f && downDistance <= 10.0f) {
        downDir.x = -x6;
        downDir.y = -y2;
        downDir.z = -z2;
        al::verticalizeVec(&offset, downDir, offset);
        f32 sideDistance = mSideDir.x * offset.x + mSideDir.y * offset.y + mSideDir.z * offset.z;
        if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
        if (sideDistance < 130.0f) {
            sead::Vector3f* front = &al::getFront(this);
            f32 frontDistance = front->x * offset.x + front->y * offset.y + front->z * offset.z;
            if (!(frontDistance > 0.0f)) frontDistance = -frontDistance;
            if (frontDistance < 125.0f) {
                isBeside = 1;
                return isBeside;
            }
        }
    }
    isBeside = 0;
    return isBeside;
}

bool DossunTail::isSensorUnderBody(al::HitSensor* sensor)
{
    sead::Vector3f offset;
    sead::Vector3f downDir;
    sead::Vector3f vector;
    s32 isUnder;
    vector.setSub(sensor->mPosition, al::getTrans(this));
    f32 x5 = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    offset.x = x5;
    offset.y = y;
    offset.z = z;
    f32 x6 = mUpDir.x;
    f32 y2 = mUpDir.y;
    f32 z2 = mUpDir.z;
    f32 downDistance = -(z2 * z + (x6 * x5 + y2 * y));
    if (downDistance >= -0.1f && downDistance <= 150.0f) {
        downDir.x = -x6;
        downDir.y = -y2;
        downDir.z = -z2;
        al::verticalizeVec(&offset, downDir, offset);
        f32 sideDistance = mSideDir.x * offset.x + mSideDir.y * offset.y + mSideDir.z * offset.z;
        if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
        if (sideDistance < 130.0f) {
            sead::Vector3f* front = &al::getFront(this);
            f32 frontDistance = front->x * offset.x + front->y * offset.y + front->z * offset.z;
            if (!(frontDistance > 0.0f)) frontDistance = -frontDistance;
            if (frontDistance < 125.0f) {
                isUnder = 1;
                return isUnder;
            }
        }
    }
    isUnder = 0;
    return isUnder;
}

void DossunTailNrvFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f shadowScale;
    DossunTail* host = (DossunTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fall");
    al::addVelocityToGravity(host, 2.4f);
    al::scaleVelocity(host, 0.98f);
    sead::Vector3f* trans = &al::getTrans(host);
    f32 y = trans->y;
    f32 fallStartY = host->mFallStartY;
    shadowScale.x = 1.0f;
    f32 x17 = 1.0f - (fallStartY - y) * 0.0025f;
    if (0.4f > x17) x17 = 0.4f;
    shadowScale.y = x17;
    shadowScale.z = 1.0f;
    al::setShadowSizeRateAll(host, shadowScale);
    if (al::isOnGround(host, 0)) {
        al::validateClipping(host);
        al::setVelocityZero(host);
        al::setNerve(host, &sDossunTailNrvLand);
    }
}

void DossunTailNrvLand::execute(al::NerveKeeper* a1)
{
    DossunTail* host = (DossunTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sDossunTailNrvTurn);
}

void DossunTailNrvWait::execute(al::NerveKeeper* a1)
{
    DossunTail* host = (DossunTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sDossunTailNrvTurn);
}

void DossunTailNrvFallSign::execute(al::NerveKeeper* a1)
{
    DossunTail* host = (DossunTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "FallSign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sDossunTailNrvFall);
}

void DossunTailNrvJumpSign::execute(al::NerveKeeper* a1)
{
    DossunTail* host = (DossunTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "JumpSign");
    if (!al::isActionEnd(host)) return;
    al::invalidateClipping(host);
    al::setNerve(host, &sDossunTailNrvJump);
}
