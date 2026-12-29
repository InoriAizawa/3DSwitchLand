#include "Enemy/SamboBodyParts.hpp"

#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/SamboBody.hpp"
#include "Enemy/SamboHead.hpp"
#include "Enemy/SamboHeadAppear.hpp"
#include "Enemy/SamboHeadParts.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SamboBodyNrvAppear.hpp"
#include "Library/Nerve/SamboBodyNrvBlowDown.hpp"
#include "Library/Nerve/SamboBodyNrvBlowDownByHead.hpp"
#include "Library/Nerve/SamboBodyNrvMove.hpp"
#include "Library/Nerve/SamboHeadNrvBlowDown.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void rp::appearCountUpCoin(al::LiveActor* actor)
{
    sead::Vector3f* actorTrans = &al::getTrans(actor);
    al::ISceneObj* itemDirector = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(itemDirector, 0x50) == 0) return;
    CountUpCoin* countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    al::setTrans(countUpCoin, *actorTrans);
    al::resetPosition(countUpCoin);
    countUpCoin->appearCountUp(0);
}

bool SamboBody::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived = mHead->isInvincibleEnd();
    if (isReceived) {
        if (!al::isNerve(this, &sSamboBodyNrvBlowDown) && !al::isNerve(this, &sSamboBodyNrvBlowDownByHead)) {
            isReceived = al::isSensorName(self, "Body");
            if (isReceived) {
                isReceived = rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sSamboBodyNrvBlowDown);
                if (isReceived) {
                    SamboHead* head = mHead;
                    if (head) {
                        head->startInvincible();
                        if (al::isMsgPlayerInvincibleAttack(msg) || al::isMsg9(msg)) mHead->blowDownWithBody(msg);
                    }
                    return true;
                }
            }
        } else {
            isReceived = false;
        }
    }
    return isReceived;
}

void SamboBody::startLand()
{
    al::tryStartAction(this, "Land");
    al::setNerve(this, &sSamboBodyNrvLand);
}

void SamboBody::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sSamboBodyNrvBlowDown) || al::isNerve(this, &sSamboBodyNrvBlowDownByHead) || !al::isSensorName(self, "Attack") || !al::isSensorPlayer(other)) return;
    al::sendMsg41(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void SamboBody::startWait()
{
    al::setNerve(this, &sSamboBodyNrvAppear);
}

void SamboBody::init(const al::ActorInitInfo& info)
{
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "SamboBody", NULL);
    al::invalidateClipping(this);
    al::initNerve(this, &sSamboBodyNrvMove, 1);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sSamboBodyNrvBlowDown, "state:BlowDown");
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    makeActorDead();
}

bool SamboBody::isBlowDown()
{
    s32 isBlow;
    if (al::isNerve(this, &sSamboBodyNrvBlowDown) && !mFlags.mIsDead) {
        isBlow = 1;
    } else {
        isBlow = 0;
    }
    return isBlow;
}

void SamboBody::startMove(s32 index, s32 interval)
{
    al::tryStartAction(this, "Move");
    al::setNerve(this, &sSamboBodyNrvMove);
    al::setSklAnimFrame(this, 0, (f32)(index * interval));
}

SamboBody::SamboBody(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBlowDownMsg = 0;
    mHead = NULL;
    mStateBlowDown = NULL;
}

void SamboHead::blowDownWithBody(u32 msg)
{
    mStateBlowDown->mMsg = msg;
    al::setNerve(this, &sSamboHeadNrvBlowDown);
}

bool SamboHead::isInvincibleEnd()
{
    return mInvincibleTimer == 0 ? 1 : 0;
}

void SamboHead::startInvincible()
{
    mInvincibleTimer = 0xF;
}

void SamboBodyNrvMove::execute(al::NerveKeeper* a1)
{

}

void SamboBodyNrvBlowDownByHead::execute(al::NerveKeeper* a1)
{
    sead::Vector3f upDir;
    SamboBody* host = (SamboBody*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "BlowDown");
    al::addVelocityToGravity(host, 3.5f);
    if (!al::isGreaterStep(host, 0x11) && (!al::isGreaterStep(host, 0xA) || !al::isCollidedWall(host))) return;
    al::startHitReactionDeath(host);
    if (!al::isMsgPlayerInvincibleAttack(host->mBlowDownMsg) && !al::isMsg9(host->mBlowDownMsg)) {
        sead::Vector3f* gravity = &al::getGravity(host);
        f32 upY = -gravity->y;
        f32 upZ = -gravity->z;
        upDir.x = -gravity->x;
        upDir.y = upY;
        upDir.z = upZ;
        rp::appearPopCoin(host, al::getTrans(host), upDir, false);
    } else {
        rp::appearCountUpCoin(host);
    }
    host->kill();
}

void SamboBodyNrvBlowDown::execute(al::NerveKeeper* a1)
{
    SamboBody* host = (SamboBody*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}
