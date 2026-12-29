#include "Enemy/Chorobon.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/ChorobonNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

bool Chorobon::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f coinTrans;
    sead::Vector3f coinWork;
    bool isReceived;
    if (mFlags.mIsDead) {
        isReceived = false;
    } else {
        isReceived = al::isSensorEnemyBody(self);
        if (isReceived) {
            if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsg9(msg)) {
                isReceived = al::isMsgPlayerInvincibleAttack(msg);
                if (isReceived) {
                    al::startHitReactionDeath(this);
                    coinWork.setAdd(al::getTrans(this), sChorobonCoinOffset);
                    coinTrans = coinWork;
                    rp::appearCountUpCoin(this, coinTrans);
                    kill();
                    return true;
                }
            } else {
                al::startHitReaction(this, "\220\332\220\107" /* 接触 */);
                isReceived = false;
            }
        }
    }
    return isReceived;
}

void Chorobon::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (mFlags.mIsDead || !al::isSensorEnemyAttack(self)) return;
    al::sendMsgEnemyAttack(other, self);
}

void Chorobon::init(const al::ActorInitInfo& info)
{
    sead::Vector3f shadowSize;
    al::initActorWithArchiveName(this, info, "Chorobon", NULL);
    al::tryGetArg0(&mMoveSpeed, info);
    sead::Vector3f* shadowSizePtr = al::getShadowSize(this, "Body");
    f32 shadowX = shadowSizePtr->x;
    f32 shadowY = shadowSizePtr->y;
    shadowSize.z = shadowSizePtr->z;
    shadowSize.x = shadowX;
    shadowSize.y = shadowY;
    if (al::tryGetArg7(&shadowSize.y, info)) al::setShadowSize(this, "Body", shadowSize);
    if (!mGenerator) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
        al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    }
    rp::initItemCountUpCoin(this, info, 1);
    al::initNerve(this, &sChorobonNrvWait, 0);
    makeActorAppeared();
}

Chorobon::Chorobon(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    mGenerator = NULL;
    mClippingTrans = *&sead::Vector3f::zero;
}

void ChorobonNrvWait::execute(al::NerveKeeper* a1)
{
    Chorobon* host = (Chorobon*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (host->mGenerator) return;
    al::moveSyncRailTurn(host, host->mMoveSpeed);
}
