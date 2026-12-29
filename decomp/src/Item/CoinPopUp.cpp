#include "Item/CoinPopUpParts.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/IUseCoinObserver.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/LifeTimer.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Movement/ReboundVelocity.hpp"
#include "Library/Nerve/CoinPopUpNrvDisappear.hpp"
#include "Library/Nerve/CoinPopUpNrvGot.hpp"
#include "Library/Nerve/CoinPopUpNrvOnSpot.hpp"
#include "Library/Nerve/CoinPopUpNrvPopUp.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/Billboard.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/CourseIdUtil.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void LifeTimer::end()
{
    bool isBlink = mIsBlink;
    mIsEnd = true;
    mTime = 0;
    if (isBlink && !mActor->mFlags.mIsDead && !mActor->mFlags.mIsClipped && mActor->mFlags.mIsHideModel && mActor->mFlags.mIsHideModel) al::showModel(mActor);
    if (mIsSound) {
        al::IUseAudioKeeper* actor = (al::IUseAudioKeeper*)(void*)mActor;
        if (actor) actor = (al::IUseAudioKeeper*)((u8*)actor + 0x8);
        al::startSe(actor, "TimerEnd");
    }
}

bool CoinPopUp::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = rp::isMsgItemGetByPlayer(msg, other);
    if (v) {
        if (!al::isNerve(this, &sCoinPopUpNrvGot)) {
            rp::getCoin(this);
            al::setNerve(this, &sCoinPopUpNrvGot);
            IUseCoinObserver* listener = mListener;
            if (listener) listener->onGetCoin();
        }
        v = true;
    }
    return v;
}

void CoinPopUp::appearOnSpot(const sead::Vector3f& trans, const s32& lifeTime)
{
    al::LiveActor::appear();
    al::setTrans(this, trans);
    al::resetPosition(this);
    al::setVelocityZero(this);
    mLifeTimer->start(lifeTime);
    al::offCollide(this);
    al::setNerve(this, &sCoinPopUpNrvOnSpot);
}

void CoinPopUp::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    mLifeTimer->end();
    mBoundNum = 0;
}

void CoinPopUp::appearWithVelocity(const sead::Vector3f& trans, const sead::Vector3f& velocity, bool isCountUp)
{
    al::LiveActor::appear();
    al::setTrans(this, trans);
    al::setVelocity(this, velocity);
    al::resetPosition(this);
    mLifeTimer->start(0x12C);
    al::startHitReaction(this, "\203\122\203\103\203\223\203\174\203\142\203\166\203\101\203\142\203\166" /* コインポップアップ */);
    al::invalidateHitSensors(this);
    al::onCollide(this);
    mIsCountUp = isCountUp;
    al::setNerve(this, &sCoinPopUpNrvPopUp);
}

void CoinPopUp::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Coin", "CoinPopUp");
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x9 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    mPoseQuat.w = quatf->w;
    mPoseQuat.x = x9;
    mPoseQuat.y = y;
    mPoseQuat.z = z;
    mLifeTimer = new LifeTimer(this, true, false);
    al::initNerve(this, &sCoinPopUpNrvPopUp, 0);
    al::onDrawClipping(this);
    makeActorDead();
}

void CoinPopUpNrvPopUp::execute(al::NerveKeeper* a1)
{
    CoinPopUp* host = (CoinPopUp*)a1->mHost;
    s32 isInWater = al::isInWater(al::getTrans(host));
    if (host->mBoundNum < 5) al::addVelocityToGravity(host, isInWater != 0 ? 0.5f : 3.5f);
    al::scaleVelocity(host, isInWater != 0 ? 0.9f : 0.997f);
    rp::rotateCoin(host, host->mPoseQuat, 0.0f);
    bool isSensorStep = al::isStep(host, 0xE);
    if (isSensorStep) al::validateHitSensors(host);
    bool isBound = al::reboundVelocityFromCollision(host, 0.53f, 0.3f, 0.3f, 4.0f);
    if (!isBound) {
        bool isLanded = al::isOnGround(host, 0);
        if (!isLanded) {
            if (host->mIsCountUp && host->mBoundNum >= 5 && !host->mIsFellAgain) {
                host->mBoundNum = 0;
                host->mIsFellAgain = true;
            }
        } else {
            al::setVelocityZero(host);
        }
    } else {
        bool isDamageFloor = rp::isCollidedFloorCode2(host);
        if (isDamageFloor || rp::isCollidedFloorCode3(host)) {
            al::startHitReaction(host, "\217\301\226\305" /* 消滅 */);
            al::setNerve(host, &sCoinPopUpNrvDisappear);
            return;
        }
        s32 boundNum = host->mBoundNum + 1;
        host->mBoundNum = boundNum;
        if (boundNum >= 5) al::setVelocityZero(host);
        sead::Vector3f* velocity = al::getVelocityPtr(host);
        al::parallelizeVec(velocity, al::getGravity(host), *velocity);
        sead::Vector3f* vector3f2 = &al::getVelocity(host);
        f32 volume = vector3f2->y * 0.04f;
        if (volume > 0.03f) al::startSeByNameWithVolume(&((al::IUseAudioKeeper&)*host), "SeOjCoinBound", volume);
        al::emitEffect(&((al::IUseEffectKeeper&)*host), "OnGround", NULL);
    }
    LifeTimer* lifeTimer = host->mLifeTimer;
    lifeTimer->update();
    if (host->mLifeTimer->mIsEnd) {
        al::setNerve(host, &sCoinPopUpNrvDisappear);
        IUseCoinObserver* listener = host->mListener;
        if (listener) listener->onDisappearCoin();
    }
}

CoinPopUp::CoinPopUp(IUseCoinObserver* listener)
    : al::MapObjActor("\217\157\214\273\203\122\203\103\203\223" /* 出現コイン */)
{
    mListener = listener;
    mLifeTimer = NULL;
    f32 x5 = sead::Quatf::unit.x;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 courseMiniature = flt((s32)data_0043050C);
    mPoseQuat.z = data_00430508;
    mPoseQuat.x = x5;
    mPoseQuat.y = s_00430504;
    mBoundNum = 0;
    mPoseQuat.w = courseMiniature;
    mIsCountUp = false;
    mIsFellAgain = false;
    rp::createCoinRotater();
}

CoinPopUp::CoinPopUp(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mListener = NULL;
    mLifeTimer = NULL;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x5 = data_00430508;
    f32 courseMiniature = flt((s32)data_0043050C);
    mPoseQuat.x = sead::Quatf::unit.x;
    mPoseQuat.y = s_00430504;
    mPoseQuat.z = x5;
    mBoundNum = 0;
    mPoseQuat.w = courseMiniature;
    mIsCountUp = false;
    mIsFellAgain = false;
    rp::createCoinRotater();
}

void CoinPopUpNrvGot::execute(al::NerveKeeper* a1)
{
    CoinPopUp* host = (CoinPopUp*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

void CoinPopUpNrvDisappear::execute(al::NerveKeeper* a1)
{
    CoinPopUp* host = (CoinPopUp*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

void CoinPopUpNrvOnSpot::execute(al::NerveKeeper* a1)
{
    CoinPopUp* host = (CoinPopUp*)a1->mHost;
    rp::rotateCoin(host, host->mPoseQuat, 0.0f);
    LifeTimer* lifeTimer = host->mLifeTimer;
    lifeTimer->update();
    if (host->mLifeTimer->mIsEnd) {
        al::setNerve(host, &sCoinPopUpNrvDisappear);
        IUseCoinObserver* listener = host->mListener;
        if (listener) listener->onDisappearCoin();
    }
}

bool CoinPopUp::isGot()
{
    return al::isNerve(this, &sCoinPopUpNrvGot);
}
