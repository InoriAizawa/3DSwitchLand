#include "Enemy/HitSensor.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Dossun.hpp"
#include "Enemy/DossunTrace.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/DossunNrvBreak.hpp"
#include "Library/Nerve/DossunNrvFall.hpp"
#include "Library/Nerve/DossunNrvFallSign.hpp"
#include "Library/Nerve/DossunNrvLand.hpp"
#include "Library/Nerve/DossunNrvRecover.hpp"
#include "Library/Nerve/DossunNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHeadPos.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool Dossun::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sDossunNrvBreak)) {
        if (al::isMsgPlayerInvincibleTouch(msg) || (al::isMsgPlayerInvincibleAttack(msg) && isSensorBesideBody(other)) || al::isMsg8(msg) || (al::isMsgPlayerStatueTouch(msg) && isSensorPressed(other))) {
            if (al::isMsgPlayerInvincibleTouch(msg)) rp::addPlayerInvincibleCombo(other, self);
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::startHitReactionBreak(this);
            al::setNerve(this, &sDossunNrvBreak);
            return true;
        }
        if (al::isNerve(this, &sDossunNrvWait) && al::isMsgPlayerFloorTouch(msg)) {
            al::setNerve(this, &sDossunNrvFallSign);
            return true;
        }
    }
    return false;
}

void Dossun::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sDossunNrvBreak)) {
        if (isSensorBesideBody(other)) al::sendMsg42(other, self);
        if (al::isSensorName(self, "Attack") && isSensorPressed(other)) al::sendMsgEnemyAttack(other, self);
    }
}

void Dossun::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sDossunNrvWait, 0);
    al::tryGetArg0(&mHeight, info);
    bool hasTraceModel = true;
    al::tryGetArg1(&hasTraceModel, info);
    if (hasTraceModel) {
        mTraceModel = new DossunTrace("\203\150\203\142\203\130\203\223(\211\363\202\352\220\325\203\202\203\146\203\213)" /* ドッスン(壊れ跡モデル) */, "DossunTrace");
        mTraceModel->init(info);
    }
    f32 shadowScale;
    if (al::tryGetArg5(&shadowScale, info)) {
        sead::Vector3f size = *al::getShadowSize(this, "Body");
        sead::Vector3f shadowSize;
        shadowSize.setMul(size, shadowScale * 0.01f);
        al::setShadowSize(this, "Body", shadowSize);
    }

    // The place in the map is where it lands: it waits above that.
    mLandTrans = al::getTrans(this);
    sead::Vector3f trans = mLandTrans;
    sead::Vector3f fall;
    fall.setMul(mUpDir, mHeight);
    trans.setAdd(trans, fall);
    al::setTrans(this, trans);
    al::calcSideDir(&mSideDir, this);
    al::calcUpDir(&mUpDir, this);

    f32 clippingRadius = 250.0f + mHeight * 0.5f;
    sead::Vector3f toCenter;
    toCenter.setMul(mUpDir, clippingRadius);
    sead::Vector3f clippingTrans;
    clippingTrans.setAdd(mLandTrans, toCenter);
    mClippingTrans = clippingTrans;
    al::setClippingInfo(this, &mClippingTrans, clippingRadius);

    mBreakModel = new al::BreakModel(this, "\203\150\203\142\203\130\203\223(\211\363\202\352\203\202\203\146\203\213)" /* ドッスン(壊れモデル) */, "DossunBreak", NULL, "Break");
    mBreakModel->init(info);
    rp::initItemCoin(this, info, 3);
    makeActorAppeared();
}

Dossun::Dossun(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mLandTrans.x = sead::Vector3f::zero.x;
    mLandTrans.y = y;
    mLandTrans.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mClippingTrans.x = sead::Vector3f::zero.x;
    mClippingTrans.y = y2;
    mClippingTrans.z = z2;
    mHeight = 500.0f;
    mSideDir = *&sead::Vector3f::ex;
    f32 x6 = sead::Vector3f::ey.x;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    f32 x5 = data_004305DC;
    mTraceModel = NULL;
    mBreakModel = NULL;
    mUpDir.x = x6;
    mUpDir.y = s_001EBDCC;
    mUpDir.z = x5;
}

void DossunNrvFall::execute(al::NerveKeeper* a1)
{
    Dossun* host = (Dossun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fall");
    al::addVelocityToGravity(host, 5.0f);
    al::scaleVelocity(host, 0.98f);
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 y = vector3f->y;
    sead::Vector3f* vector3f2 = &al::getVelocity(host);
    if (!(y + vector3f2->y < host->mLandTrans.y)) return;
    al::setTrans(host, host->mLandTrans);
    al::setVelocityZero(host);
    al::setNerve(host, &sDossunNrvLand);
}

void DossunNrvLand::execute(al::NerveKeeper* a1)
{
    Dossun* host = (Dossun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sDossunNrvRecover);
}

void DossunNrvWait::execute(al::NerveKeeper* a1)
{
    Dossun* host = (Dossun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        al::setVelocityZero(host);
    }
    if (!host->isPlayerNear()) return;
    al::setNerve(host, &sDossunNrvFallSign);
}

void DossunNrvBreak::execute(al::NerveKeeper* a1)
{
    sead::Vector3f coinTrans;
    sead::Vector3f vector;
    Dossun* host = (Dossun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::BreakModel* breakModel = host->mBreakModel;
        breakModel->appear();
        DossunTrace* traceModel = host->mTraceModel;
        if (traceModel) {
            al::setTrans(traceModel, host->mLandTrans);
            DossunTrace* traceModel2 = host->mTraceModel;
            traceModel2->appear();
        }
        vector.setAdd(al::getTrans(host), sDossunCoinOffset);
        coinTrans = vector;
        rp::appearCountUpCoinThreeAbove(host, coinTrans);
    }
    if (!al::isGreaterEqualStep(host, 2)) return;
    host->kill();
}

void DossunNrvRecover::execute(al::NerveKeeper* a1)
{
    sead::Vector3f recoverVelocity2;
    sead::Vector3f heightOffset;
    sead::Vector3f topTrans;
    sead::Vector3f recoverVelocity;
    sead::Vector3f vector;
    Dossun* host = (Dossun*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Recover");
        vector.setMul(host->mUpDir, 10.0f);
        recoverVelocity = vector;
        al::setVelocity(host, recoverVelocity);
    }
    topTrans = host->mLandTrans;
    recoverVelocity2.setMul(host->mUpDir, host->mHeight);
    heightOffset = recoverVelocity2;
    topTrans.setAdd(topTrans, heightOffset);
    sead::Vector3f* vector3f = &al::getTrans(host);
    if (vector3f->y >= topTrans.y) {
        al::setTrans(host, topTrans);
        al::setVelocityZero(host);
        al::setNerve(host, &sDossunNrvWait);
    }
}

void DossunNrvFallSign::execute(al::NerveKeeper* a1)
{
    Dossun* host = (Dossun*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "FallSign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sDossunNrvFall);
}

bool Dossun::isPlayerNear()
{
    sead::Vector3f playerOffset;
    sead::Vector3f vector;
    s32 isNear;
    if (!rp::isPlayerInvincible()) {
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        vector.setSub(*vector3f, al::getTrans(this));
        playerOffset = vector;
        sead::Vector3f* vector3f2 = &al::getGravity(this);
        if (vector3f2->x * playerOffset.x + vector3f2->y * playerOffset.y + vector3f2->z * playerOffset.z >= -0.1f) {
            al::verticalizeVec(&playerOffset, al::getGravity(this), playerOffset);
            f32 sideDistance = mSideDir.x * playerOffset.x + mSideDir.y * playerOffset.y + mSideDir.z * playerOffset.z;
            if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
            if (sideDistance < 600.0f) {
                sead::Vector3f* vector3f3 = &al::getFront(this);
                f32 frontDistance = vector3f3->x * playerOffset.x + vector3f3->y * playerOffset.y + vector3f3->z * playerOffset.z;
                if (!(frontDistance > 0.0f)) frontDistance = -frontDistance;
                if (frontDistance < 550.0f) {
                    isNear = 1;
                    return isNear;
                }
            }
        }
    }
    isNear = 0;
    return isNear;
}

bool Dossun::isSensorBesideBody(al::HitSensor* sensor)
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
    if (downDistance >= -400.0f && downDistance <= 10.0f) {
        downDir.x = -x6;
        downDir.y = -y2;
        downDir.z = -z2;
        al::verticalizeVec(&offset, downDir, offset);
        f32 sideDistance = mSideDir.x * offset.x + mSideDir.y * offset.y + mSideDir.z * offset.z;
        if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
        if (sideDistance < 234.0f) {
            sead::Vector3f* vector3f = &al::getFront(this);
            f32 frontDistance = vector3f->x * offset.x + vector3f->y * offset.y + vector3f->z * offset.z;
            if (!(frontDistance > 0.0f)) frontDistance = -frontDistance;
            if (frontDistance < 130.0f) {
                isBeside = 1;
                return isBeside;
            }
        }
    }
    isBeside = 0;
    return isBeside;
}

// Whether the sensor is under the Thwomp while it falls and is about to land.
bool Dossun::isSensorPressed(al::HitSensor* sensor)
{
    sead::Vector3f playerHeadPos;
    bool isPressed = isSensorUnderBody(sensor);
    if (isPressed) {
        sead::Vector3f* vector3f = &al::getTrans(this);
        if (vector3f->y - mLandTrans.y <= 300.0f) {
            rp::getPlayerHeadPos(&playerHeadPos);
            if (playerHeadPos.y - mLandTrans.y >= -50.0f && !al::isNerve(this, &sDossunNrvRecover) && !al::isNerve(this, &sDossunNrvWait) && !al::isNerve(this, &sDossunNrvFallSign) && !al::isNerve(this, &sDossunNrvLand) && !al::isNerve(this, &sDossunNrvBreak)) {
                isPressed = true;
                return isPressed;
            }
        }
        isPressed = false;
    }
    return isPressed;
}

bool Dossun::isSensorUnderBody(al::HitSensor* sensor)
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
    if (downDistance >= -400.0f && downDistance <= 150.0f) {
        downDir.x = -x6;
        downDir.y = -y2;
        downDir.z = -z2;
        al::verticalizeVec(&offset, downDir, offset);
        f32 sideDistance = mSideDir.x * offset.x + mSideDir.y * offset.y + mSideDir.z * offset.z;
        if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
        if (sideDistance < 234.0f) {
            sead::Vector3f* vector3f = &al::getFront(this);
            f32 frontDistance = vector3f->x * offset.x + vector3f->y * offset.y + vector3f->z * offset.z;
            if (!(frontDistance > 0.0f)) frontDistance = -frontDistance;
            if (frontDistance < 130.0f) {
                isUnder = 1;
                return isUnder;
            }
        }
    }
    isUnder = 0;
    return isUnder;
}
