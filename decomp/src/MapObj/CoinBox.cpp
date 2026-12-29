#include "MapObj/CoinBox.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModelParts.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CoinBoxNrvAttach.hpp"
#include "Library/Nerve/CoinBoxNrvBlow.hpp"
#include "Library/Nerve/CoinBoxNrvReaction.hpp"
#include "Library/Nerve/CoinBoxNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerBlockRemoveInfo.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PlayerWearBoxTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool rp::tryWearCoinBox(al::HitSensor* playerSensor, al::HitSensor* boxSensor)
{
    s32 b18;
    s32 v = field<s32>(playerSensor->mParentActor, 0xA4);
    vcall<void>(v, 0x1C);
    b18 = 1;
    return ((PlayerWearBox*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xAC))->wear(b18, boxSensor);
}

void al::setShadowSizeRate(al::LiveActor* actor, const char* shadowName, const sead::Vector3f& rate)
{
    actor->mShadowKeeper->findShadow(shadowName)->mSizeRate = rate;
}

bool CoinBox::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v;
    if (!al::isSensorPlayer(other)) {
        v = al::isSensorKickKoura(other);
        if (!v) return v;
    }
    if (!al::isMsg31(msg)) {
        if (al::isNerve(this, &sCoinBoxNrvWait)) {
            if (al::isMsg3(msg)) {
                if (!rp::tryWearCoinBox(other, self)) goto L7E;
                mPlayerSensor = other;
                al::invalidateClipping(this);
                al::invalidateHitSensors(this);
                al::showSilhouetteModel(this);
                al::invalidateCollisionParts(this);
                al::setNerve(this, &sCoinBoxNrvAttach);
            }
            if (al::isMsgPlayerRollingAttack(msg)) goto L7E;
            if (rp::isMsgHipDrop5Or8(msg) || al::isMsgPlayerTailAttack(msg) || al::isMsg34(msg)) {
                al::tryStartAction(this, "Reaction");
                al::setNerve(this, &sCoinBoxNrvReaction);
                return false;
            }
        }
        if (al::isNerve(this, &sCoinBoxNrvReaction) && al::isMsg3(msg)) {
            if (!rp::tryWearCoinBox(other, self)) goto L7E;
            mPlayerSensor = other;
            al::invalidateClipping(this);
            al::invalidateHitSensors(this);
            al::showSilhouetteModel(this);
            al::invalidateCollisionParts(this);
            al::setNerve(this, &sCoinBoxNrvAttach);
        }
        return false;
    L7E:;
        al::tryStartAction(this, "Reaction");
        al::setNerve(this, &sCoinBoxNrvReaction);
    } else {
        PlayerBlockRemoveInfo* playerBlockRemoveInfo = rp::getPlayerBlockRemoveInfo(other);
        blow(playerBlockRemoveInfo->mIsAtGoal, playerBlockRemoveInfo->mIsBlowLow);
    }
    v = true;
    return v;
}

void CoinBox::init(const al::ActorInitInfo& info)
{
    f32 shadowLength;
    s32 coinNum;
    sead::Vector3f vector;
    al::initActorWithArchiveName(this, info, "CoinBox", NULL);
    al::initNerve(this, &sCoinBoxNrvWait, 0);
    if (!al::isPlaced(info)) {
        makeActorDead();
    } else {
        makeActorAppeared();
    }
    al::validateShadow(this, "Wait");
    al::invalidateShadow(this, "Body");
    al::offCollide(this);
    coinNum = -1;
    al::tryGetArg0(&coinNum, info);
    mCoinNum = coinNum;
    if (al::tryGetArg1(&shadowLength, info)) {
        sead::Vector3f* vector3f = al::getShadowSize(this, "Wait");
        f32 x26 = shadowLength / vector3f->y;
        vector.x = 1.0f;
        vector.y = x26;
        vector.z = 1.0f;
        al::setShadowSizeRate(this, "Wait", vector);
    }
    rp::initItemCountUpCoin(this, info, 1);
}

void CoinBox::appear()
{
    al::LiveActor::appear();
    al::validateHitSensors(this);
    al::validateClipping(this);
    al::offCollide(this);
    al::validateShadow(this, "Wait");
    al::invalidateShadow(this, "Body");
    al::setNerve(this, &sCoinBoxNrvWait);
}

void CoinBoxNrvBlow::execute(al::NerveKeeper* a1)
{
    ((CoinBox*)a1->mHost)->exeBlow();
}

void CoinBoxNrvAttach::execute(al::NerveKeeper* a1)
{
    ((CoinBox*)a1->mHost)->exeAttach();
}

void CoinBox::blow(bool isAtGoal, bool isBlowLow)
{
    sead::Vector3f vector;
    mIsRemovedAtGoal = isAtGoal;
    al::calcFrontDir(&vector, mPlayerSensor->mParentActor);
    vector.setMul(vector, -8.5f);
    vector.y = isBlowLow ? 20.0f : 32.5f;
    *al::getVelocityPtr(this) = vector;
    mPlayerSensor = NULL;
    al::tryStartAction(this, "Blow");
    if (!isAtGoal) {
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePvDamageS");
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRemovedItem");
    } else {
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRemovedItemAtGoal");
    }
    al::setNerve(this, &sCoinBoxNrvBlow);
}

CoinBox::CoinBox(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPlayerSensor = NULL;
    mMoveDistance = 0.0f;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mCoinNum = 0;
    mLastTrans.x = x5;
    mLastTrans.y = y;
    mLastTrans.z = z;
    mIsRemovedAtGoal = false;
}

void CoinBoxNrvWait::execute(al::NerveKeeper* a1)
{
    CoinBox* host = (CoinBox*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::hideSilhouetteModel(host);
    al::tryStartAction(host, "WaitItemStop");
}

void CoinBoxNrvReaction::execute(al::NerveKeeper* a1)
{
    CoinBox* host = (CoinBox*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sCoinBoxNrvWait);
}
