#include "Enemy/TentenParts.hpp"

#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/Tenten.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/ItemDirectorInit.hpp"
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
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/TentenNrvBlowDown.hpp"
#include "Library/Nerve/TentenNrvHipDropDown.hpp"
#include "Library/Nerve/TentenNrvPressDown.hpp"
#include "Library/Nerve/TentenNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void rp::appearOneUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    sead::Quatf itemQuat;
    al::ISceneObj* itemDirector = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(itemDirector, 0x52) == 0) {
        s32 oneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (oneUp != 0) oneUp += 0x64;
        vcall<void>(oneUp, 0x0, (s32)&trans, (s32)&quat);
        return;
    }
    itemQuat = quat;
    al::rotateQuatYDirDegree(&itemQuat, itemQuat, -30.0f);
    s32 firstOneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
    if (firstOneUp != 0) firstOneUp += 0x64;
    vcall<void>(firstOneUp, 0x0, (s32)&trans, (s32)&itemQuat);
    al::rotateQuatYDirDegree(&itemQuat, itemQuat, 60.0f);
    s32 secondOneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
    if (secondOneUp != 0) secondOneUp += 0x64;
    vcall<void>(secondOneUp, 0x0, (s32)&trans, (s32)&itemQuat);
}

bool Tenten::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    TentenNrvHipDropDown* tentenNrvHipDropDown;
    if (!mFlags.mIsDead && !al::isNerve(this, &sTentenNrvBlowDown) && !al::isNerve(this, &sTentenNrvPressDown) && !al::isNerve(this, &sTentenNrvHipDropDown)) {
        if (rp::tryKillByMsg(msg, this)) {
            rp::appearCoinByMsg(this, msg);
            return true;
        }
        if (al::isSensorName(self, "Body")) {
            if (rp::isMsgPlayerHipDropAll(msg)) {
                tentenNrvHipDropDown = &sTentenNrvHipDropDown;
            } else {
                tentenNrvHipDropDown = (TentenNrvHipDropDown*)&sTentenNrvPressDown;
            }
            if (rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, tentenNrvHipDropDown) || rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sTentenNrvBlowDown)) return true;
        }
    }
    return false;
}

void Tenten::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (mFlags.mIsDead || al::isNerve(this, &sTentenNrvBlowDown) || al::isNerve(this, &sTentenNrvPressDown) || al::isNerve(this, &sTentenNrvHipDropDown) || !al::isSensorPlayer(other) || !al::isSensorName(self, "Attack")) return;
    al::sendMsg41(other, self);
    rp::sendMsgEnemyAttackUnlessTrampled(other, self);
}

void Tenten::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "TentenGenerator")) {
        if (al::isEqualString(objectName, "TentenWingGenerator")) {
            al::initActorWithArchiveName(this, info, "TentenWing", NULL);
            al::tryStartAction(this, "FlyWait");
        }
    } else {
        al::initActorWithArchiveName(this, info, "Tenten", NULL);
        al::tryStartAction(this, "Walk");
    }
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    al::initNerve(this, &sTentenNrvWait, 2);
    al::invalidateClipping(this);
    al::tryGetArg5(&mIsCountUpCoin, info);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sTentenNrvBlowDown, "state:BlowDown");
    EnemyStatePressDown* stateHipDropDown = new EnemyStatePressDown(this, NULL, NULL);
    mStateHipDropDown = stateHipDropDown;
    al::initNerveState(this, (al::NerveStateBase*)stateHipDropDown, &sTentenNrvHipDropDown, "state:HipDropDown");
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    al::tryGetArg7(&mIsFaceFront, info);
    makeActorAppeared();
}

void Tenten::kill()
{
    sead::Vector3f upDir;
    if (mIsOneUp) {
        sead::Quatf* actorQuat = &al::getQuat(this);
        rp::appearOneUp(this, al::getTrans(this), *actorQuat);
    }
    if (!mIsCountUpCoin) {
        sead::Vector3f* gravity = &al::getGravity(this);
        f32 upX = -gravity->x;
        f32 upY = -gravity->y;
        upDir.z = -gravity->z;
        upDir.x = upX;
        upDir.y = upY;
        rp::appearPopCoinsRandom(this, al::getTrans(this), upDir, 1, 0.1f, false);
    }
    al::LiveActor::kill();
}

Tenten::Tenten(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSpeed = 6.0f;
    mIsFaceFront = false;
    mIsOneUp = false;
    mStateBlowDown = NULL;
    mStateHipDropDown = NULL;
    mIsCountUpCoin = true;
}

void TentenNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Tenten* host = (Tenten*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void TentenNrvWait::execute(al::NerveKeeper* a1)
{

}

void TentenNrvPressDown::execute(al::NerveKeeper* a1)
{
    Tenten* host = (Tenten*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    if (host->mIsCountUpCoin) rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void TentenNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    Tenten* host = (Tenten*)a1->mHost;
    if (host->mIsCountUpCoin) rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::updateNerveState(host)) return;
    host->kill();
}
