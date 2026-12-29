#include "MapObj/PhotoAlbum.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/PhotoAlbumNrvAppear.hpp"
#include "Library/Nerve/PhotoAlbumNrvOpen.hpp"
#include "Library/Nerve/PhotoAlbumNrvOpenEnd.hpp"
#include "Library/Nerve/PhotoAlbumNrvReaction.hpp"
#include "Library/Nerve/PhotoAlbumNrvTrampled.hpp"
#include "Library/Nerve/PhotoAlbumNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool PhotoAlbum::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isMsg41(msg)) {
        if ((!al::isMsgPlayerTrample(msg) && !rp::isMsgPlayerHipDropAll(msg)) || (!al::isNerve(this, &sPhotoAlbumNrvWait) && (al::isMsgPlayerTailAttack(msg) || (!al::isNerve(this, &sPhotoAlbumNrvReaction) && !al::isNerve(this, &sPhotoAlbumNrvTrampled)) || !al::isGreaterEqualStep(this, 6)))) {
            if ((al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangBreak(msg) || al::isMsgPlayerTailAttack(msg)) && (al::isNerve(this, &sPhotoAlbumNrvWait) || (!al::isMsgPlayerTailAttack(msg) && (al::isNerve(this, &sPhotoAlbumNrvReaction) || al::isNerve(this, &sPhotoAlbumNrvTrampled)) && al::isGreaterEqualStep(this, 6)))) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                al::invalidateClipping(this);
                al::setNerve(this, &sPhotoAlbumNrvReaction);
                return true;
            }
            if (rp::isMsgBindStart(msg) && rp::isPlayerOnGround() && (al::isNerve(this, &sPhotoAlbumNrvWait) || al::isNerve(this, &sPhotoAlbumNrvReaction) || al::isNerve(this, &sPhotoAlbumNrvTrampled))) return true;
            if (rp::isMsgBindInit(msg)) {
                PlayerBindPuppet* puppet = rp::startPlayerPuppet(self, other);
                mPlayerPuppet = puppet;
                rp::calcPuppetQuat(&mPuppetQuat, puppet);
                sead::Vector3f* trans = &al::getTrans(this);
                mPuppetFront.setSub(*trans, rp::getPuppetTrans(mPlayerPuppet));
                mPuppetFront.y = 0.0f;
                if (al::normalizeOrZero(&mPuppetFront)) al::calcFrontDir(&mPuppetFront, this);
                rp::invalidateStageOperation();
                al::invalidateClipping(this);
                al::setNerve(this, &sPhotoAlbumNrvOpen);
                return true;
            }
            isReceived = rp::isMsgBindCancel(msg);
            if (isReceived) {
                al::setNerve(this, &sPhotoAlbumNrvWait);
                return true;
            }
        } else {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::invalidateClipping(this);
            al::setNerve(this, &sPhotoAlbumNrvTrampled);
            isReceived = true;
        }
        return isReceived;
    }
    return true;
}

void PhotoAlbum::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorNpc(self)) return;
    al::sendMsg41(other, self);
}

void PhotoAlbum::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sPhotoAlbumNrvAppear, 0);
    al::invalidateClipping(this);
    if (al::isExistJoint(this, "Album")) al::initJointLocalYRotator(this, &mRotateY, "Album");
    makeActorAppeared();
}

PhotoAlbum::PhotoAlbum(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPlayerPuppet = NULL;
    mPuppetQuat = *&sead::Quatf::unit;
    mPuppetFront = *&sead::Vector3f::ez;
    mRotateY = 0.0f;
}

void PhotoAlbumNrvOpen::execute(al::NerveKeeper* a1)
{
    PhotoAlbum* host = (PhotoAlbum*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("Wait"));
        al::tryStartAction(host, "Open");
        host->mRotateY = 0.0f;
    }
    al::turnQuatToDirectionH(&host->mPuppetQuat, host->mPuppetFront, 20.0f);
    rp::setPuppetQuat(host->mPlayerPuppet, host->mPuppetQuat);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPhotoAlbumNrvOpenEnd);
}

void PhotoAlbumNrvWait::execute(al::NerveKeeper* a1)
{
    PhotoAlbum* host = (PhotoAlbum*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateClipping(host);
        al::tryStartAction(host, "Wait");
    }
    host->mRotateY = al::modf(host->mRotateY + -3.0f + 360.0f, 360.0f);
}

void PhotoAlbumNrvAppear::execute(al::NerveKeeper* a1)
{
    PhotoAlbum* host = (PhotoAlbum*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Appear");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPhotoAlbumNrvWait);
}

void PhotoAlbumNrvOpenEnd::execute(al::NerveKeeper* a1)
{

}

void PhotoAlbumNrvReaction::execute(al::NerveKeeper* a1)
{
    PhotoAlbum* host = (PhotoAlbum*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    host->mRotateY = al::modf(host->mRotateY + -3.0f + 360.0f, 360.0f);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPhotoAlbumNrvWait);
}

void PhotoAlbumNrvTrampled::execute(al::NerveKeeper* a1)
{
    PhotoAlbum* host = (PhotoAlbum*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Trampled");
    host->mRotateY = al::modf(host->mRotateY + -3.0f + 360.0f, 360.0f);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPhotoAlbumNrvWait);
}
