#include "Item/CoinRedParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinRed.hpp"
#include "Item/CoinRedStarter_60.hpp"
#include "Item/IUseItemPose.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/LifeTimer.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/CoinRedNrvAppear.hpp"
#include "Library/Nerve/CoinRedNrvGot.hpp"
#include "Library/Nerve/CoinRedNrvTimeUp.hpp"
#include "Library/Nerve/CoinRedNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/Billboard.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "Sequence/CourseIdUtil.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool CoinRed::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGetByPlayer(msg, other) || (!al::isNerve(this, &sCoinRedNrvAppear) && !al::isNerve(this, &sCoinRedNrvWait))) return false;
    rp::addCoin();
    al::startHitReaction(this, "\220\324\203\122\203\103\203\223\203\121\203\142\203\147" /* 赤コインゲット */);
    al::setNerve(this, &sCoinRedNrvGot);
    CoinRedStarter_60* starter = mStarter;
    starter->onCoinGot(&((IUseItemPose&)*this));
    return true;
}

void CoinRed::start(s32 time)
{
    appear();
    mLifeTimer->start(time);
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
    al::setNerve(this, &sCoinRedNrvAppear);
}

void CoinRed::initAfterPlacement()
{
    sead::Vector3f lineWork;
    sead::Vector3f startWork;
    sead::Vector3f offset;
    sead::Vector3f upDir;
    sead::Vector3f startTrans;
    sead::Vector3f lineOffset;
    sead::Vector3f startOffsetWork;
    if (mMtxConnector) {
        al::calcUpDirByQuat(&upDir, this);
        sead::Vector3f* trans = &al::getTrans(this);
        startOffsetWork.setMul(upDir, 50.0f);
        offset = startOffsetWork;
        startWork.setAdd(*trans, offset);
        startTrans = startWork;
        lineWork.setMul(upDir, -450.0f);
        f32 lineX = lineWork.x;
        f32 lineY = lineWork.y;
        f32 lineZ = lineWork.z;
        offset.x = lineX;
        offset.y = lineY;
        offset.z = lineZ;
        lineOffset.x = lineX;
        lineOffset.y = lineY;
        lineOffset.z = lineZ;
        al::attachMtxConnectorToCollision(mMtxConnector, this, startTrans, lineOffset);
    }
    if (!mCollider) mIsInWater = al::isInWater(al::getTrans(this));
}

void CoinRed::init(const al::ActorInitInfo& info)
{
    s32 shadowLength;
    sead::Vector3f shadowSize;
    s32 isConnectMtx[2];
    al::initActor(this, info);
    sead::Quatf* quat = &al::getQuat(this);
    f32 quatX = quat->x;
    f32 quatY = quat->y;
    f32 quatZ = quat->z;
    mInitQuat.w = quat->w;
    mInitQuat.x = quatX;
    mInitQuat.y = quatY;
    mInitQuat.z = quatZ;
    rp::moveTransLocalUp70(this);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    mInitTrans.z = trans->z;
    mInitTrans.x = transX;
    mInitTrans.y = transY;
    field<s32>(isConnectMtx, 0x0) = -1;
    if (al::tryGetArg0((s32*)isConnectMtx, info) && field<s32>(isConnectMtx, 0x0) == 1) {
        mMtxConnector = new al::MtxConnector();
    }
    shadowLength = -1;
    if (al::tryGetArg2(&shadowLength, info)) {
        sead::Vector3f* shadowSizePtr = al::getShadowSize(this, 0);
        f32 shadowX = shadowSizePtr->x;
        f32 shadowY = shadowSizePtr->y;
        shadowSize.z = shadowSizePtr->z;
        shadowSize.x = shadowX;
        shadowSize.y = shadowY;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
    }
    mLifeTimer = new LifeTimer(this, true, false);
    al::initNerve(this, &sCoinRedNrvAppear, 0);
    al::onDrawClipping(this);
    makeActorDead();
}

void CoinRed::control()
{
    if (!mMtxConnector) return;
    al::setTrans(this, mInitTrans);
    al::connectPoseQT(this, mMtxConnector);
}

CoinRed::CoinRed(CoinRedStarter_60* starter)
    : al::MapObjActor("\220\324\203\122\203\103\203\223" /* 赤コイン */)
{
    f32 z;
    f32 y;
    mMtxConnector = NULL;
    mStarter = starter;
    mLifeTimer = NULL;
    f32 quatX = sead::Quatf::unit.x;
    f32 quatY = flt((s32)data_00430504);
    f32 quatZ = data_00430508;
    mInitQuat.w = flt((s32)data_0043050C);
    mInitQuat.x = quatX;
    mInitQuat.y = quatY;
    mInitQuat.z = quatZ;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mInitTrans.x = sead::Vector3f::zero.x;
    mInitTrans.y = y;
    mInitTrans.z = z;
    mIsInWater = false;
    rp::createCoinRotater();
}

void CoinRedNrvWait::execute(al::NerveKeeper* a1)
{
    CoinRed* host = (CoinRed*)a1->mHost;
    if (!host->mIsInWater) {
        rp::setQuatCoinRotateY(host, sead::Quatf::unit, 0.0f);
    } else {
        rp::updateCoinRotateInWater(host, sead::Quatf::unit, 0.0f);
    }
    LifeTimer* lifeTimer = host->mLifeTimer;
    lifeTimer->update();
    if (!host->mLifeTimer->mIsEnd) return;
    al::setNerve(host, &sCoinRedNrvTimeUp);
    CoinRedStarter_60* starter = host->mStarter;
    starter->onCoinTimeUp();
}

void CoinRedNrvAppear::execute(al::NerveKeeper* a1)
{
    CoinRed* host = (CoinRed*)a1->mHost;
    f32 rotateDegree = al::calcNerveEaseValue(host, 0x1B, -450.0f, 0.0f);
    if (!host->mIsInWater) {
        rp::setQuatCoinRotateY(host, sead::Quatf::unit, rotateDegree);
    } else {
        rp::updateCoinRotateInWater(host, sead::Quatf::unit, rotateDegree);
    }
    LifeTimer* lifeTimer = host->mLifeTimer;
    lifeTimer->update();
    if (!al::isGreaterEqualStep(host, 0x1B)) return;
    al::setNerve(host, &sCoinRedNrvWait);
}

void CoinRedNrvGot::execute(al::NerveKeeper* a1)
{
    CoinRed* host = (CoinRed*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

void CoinRedNrvTimeUp::execute(al::NerveKeeper* a1)
{
    CoinRed* host = (CoinRed*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

bool CoinRed::isTimeUp()
{
    return al::isNerve(this, &sCoinRedNrvTimeUp);
}

bool CoinRed::isGot()
{
    return al::isNerve(this, &sCoinRedNrvGot);
}
