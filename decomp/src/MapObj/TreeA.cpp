#include "MapObj/TreeAParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeANrvJump.hpp"
#include "Library/Nerve/TreeANrvRollingAttack.hpp"
#include "Library/Nerve/TreeANrvRollingAttackCoin.hpp"
#include "Library/Nerve/TreeANrvShake.hpp"
#include "Library/Nerve/TreeANrvWait.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvCatch.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandEnd.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandTurn.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvJump.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvLand.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvSlideDown.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvTurn.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/TreeAAppearItem.hpp"
#include "MapObj/TreeAItemKind.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void rp::initItemPatapataWing(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerPatapataWing(actor, actorName, info);
}

bool TreeAPlayerBinder::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v;
    if (!rp::isMsgBindStart(msg)) {
        if (!rp::isMsgBindInit(msg)) {
            if (al::isMsg59(msg)) {
                if (al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvWait)) return false;
                rp::sendPuppetMsg59(mPuppet);
                return true;
            }
            v = rp::isMsgBindCancel(msg);
            if (v) {
                mTree->endBind();
                rp::endPuppetAndNull(&mPuppet, NULL);
                al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvWait);
                return true;
            }
        } else {
            mPuppet = rp::startPlayerPuppet(self, other);
            al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvCatch);
            v = true;
        }
    } else {
        v = al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvWait);
        if (v) {
            if (!rp::isPlayerOnGround()) return true;
            return false;
        }
    }
    return v;
}

void TreeA::calcAnim()
{
    sead::Vector3f climbTrans;
    sead::Vector3f climbFront;
    al::LiveActor::calcAnim();
    TreeAPlayerBinder* playerBinder = mPlayerBinder;
    if (playerBinder->mPuppet && !al::isNerve((al::LiveActor*)playerBinder, &sTreeAPlayerBinderNrvLand)) {
        playerBinder->mTree->calcClimbPose(&climbTrans, &climbFront, playerBinder->mHeight, playerBinder->mAngle);
        rp::setPuppetTrans(playerBinder->mPuppet, climbTrans);
        rp::setPuppetFront(playerBinder->mPuppet, climbFront);
    }
}

void TreeANrvJump::execute(al::NerveKeeper* a1)
{
    ((TreeA*)a1->mHost)->exeReaction();
}

void rp::initItemFireFlowerAndKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerFireFlower(actor, actorName, info);
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName, info);
}

void rp::initItemBoomerangFlowerAndKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerBoomerangFlower(actor, actorName, info);
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName, info);
}

bool TreeA::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsgPlayerRollingAttack(msg)) {
        if ((!rp::isMsgItemGet(msg) || (!al::isVelocityFast(al::getPlayerActor(), 3.0f) && !mPlayerBinder->isClimbing())) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg)) return mPlayerBinder->receiveMsg(msg, other, self);
        if (al::isSensorName(self, "Leaf") && al::isNerve(this, &sTreeANrvWait)) al::setNerve(this, &sTreeANrvShake);
    } else if (!al::isNerve(this, &sTreeANrvRollingAttack) && !al::isNerve(this, &sTreeANrvRollingAttackCoin)) {
        al::setNerve(this, &sTreeANrvRollingAttack);
    }
    return false;
}

void TreeA::startBind()
{
    al::CameraTicket* cameraTicket = mCameraTicket;
    if (cameraTicket) al::startCamera(cameraTicket);
    bool isInvalidClipping = mFlags.mIsInvalidClipping;
    field<u8>(this, 0x5F) = isInvalidClipping;
    if (isInvalidClipping) return;
    al::invalidateClipping(this);
}

void TreeA::attackSensor(al::HitSensor* self, al::HitSensor* other)
{

}

void TreeANrvRollingAttackCoin::execute(al::NerveKeeper* a1)
{
    ((TreeA*)a1->mHost)->exeRollingAttackCoin();
}

void TreeA::calcClimbPose(sead::Vector3f* trans, sead::Vector3f* front, f32 height, f32 degree)
{
    sead::Vector3f climbTrans;
    sead::Vector3f offset;
    sead::Vector3f treeFront;
    sead::Vector3f up;
    sead::Vector3f vector;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    sead::Vector3f* treeTrans = &al::getTrans(this);
    vector.setMul(up, height);
    offset = vector;
    climbTrans.setAdd(*treeTrans, offset);
    *trans = climbTrans;
    treeFront = sead::Vector3f::ez;
    al::calcFrontDirByQuat(&treeFront, this);
    f32 x16 = -treeFront.x;
    f32 x17 = -treeFront.y;
    f32 x18 = -treeFront.z;
    offset.x = x16;
    front->x = x16;
    front->y = x17;
    front->z = x18;
    al::rotateVectorDegree(front, up, degree);
}

void TreeA::initAfterPlacement()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f up;
    sead::Vector3f startOffset;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    f32 z;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    vector.setMul(up, -200.0f);
    arrow = vector;
    sead::Vector3f* trans = &al::getTrans(this);
    vector2.setMul(up, 50.0f);
    startOffset = vector2;
    vector3.setAdd(*trans, startOffset);
    arrowStart = vector3;
    al::attachMtxConnectorToCollision(mMtxConnector, this, arrowStart, arrow);
    sead::Vector3f* initTrans = &al::getTrans(this);
    f32 x19 = initTrans->x;
    f32 y = initTrans->y;
    mInitTrans.z = initTrans->z;
    mInitTrans.x = x19;
    mInitTrans.y = y;
    sead::Quatf* initQuat = &al::getQuat(this);
    f32 x24 = initQuat->x;
    f32 y2 = initQuat->y;
    z = initQuat->z;
    mInitQuat.w = initQuat->w;
    mInitQuat.x = x24;
    mInitQuat.y = y2;
    mInitQuat.z = z;
}

void TreeA::init(const al::ActorInitInfo& info)
{
    s32 isDropCoin;
    al::initActor(this, info);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 x5 = trans->x;
    f32 y = trans->y;
    mBindSensorPos.z = trans->z;
    mBindSensorPos.x = x5;
    mBindSensorPos.y = y;
    al::setHitSensorPosPtr(this, "Bind", &mBindSensorPos);
    mCameraTicket = al::initObjectCamera(this, info, "");
    mMtxConnector = new al::MtxConnector();
    al::initNerve(this, &sTreeANrvWait, 0);
    mItemKind = cTreeAItemKind_None;
    al::tryGetArg0((s32*)&mItemKind, info);
    switch (mItemKind + 2) {
    case 0:
        rp::initItemPatapataWing(this, info);
        break;
    case 3:
        rp::initItemOneUp(this, info, 1);
        break;
    case 4:
        rp::initItemFireFlowerAndKinokoSuper(this, info);
        break;
    case 5:
        rp::initItemSuperLeafAndKinokoSuper(this, info);
        break;
    case 6:
        rp::initItemSuperStar(this, info);
        break;
    case 7:
        rp::initItemPoison(this, info);
        break;
    case 8:
        rp::initItemBoomerangFlowerAndKinokoSuper(this, info);
        break;
    case 1: case 2: default:
        break;
    }
    unkAC = 0;
    al::tryGetArg1(&unkAC, info);
    isDropCoin = 0;
    al::tryGetArg2(&isDropCoin, info);
    if (isDropCoin != 0) {
        mCoinNum = 6;
        mAppearedCoinNum = 0;
        rp::initItemPopCoin(this, info, 6);
    }
    makeActorAppeared();
    TreeAPlayerBinder* playerBinder = mPlayerBinder;
    playerBinder->init();
    TreeAPlayerBinder* playerBinder2 = mPlayerBinder;
    playerBinder2->appear();
}

void TreeA::control()
{
    sead::Vector3f up;
    sead::Vector3f topTrans;
    f32 y;
    f32 x = sead::Vector3f::ey.x;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    up.z = data_004305DC;
    up.x = x;
    up.y = s_001EBDCC;
    al::calcUpDirByQuat(&up, this);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 x6 = trans->x;
    y = trans->y;
    topTrans.z = trans->z;
    topTrans.x = x6;
    topTrans.y = y;
    topTrans.setMulAdd(550.0f, up, topTrans);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    al::calcClosestSegmentPoint(&mBindSensorPos, rp::getPlayerPos(), *vector3f2, topTrans);
    al::setTrans(this, mInitTrans);
    al::setQuat(this, mInitQuat);
    al::connectPoseQT(this, mMtxConnector);
    TreeAPlayerBinder* playerBinder = mPlayerBinder;
    playerBinder->update();
}

void TreeA::endBind()
{
    al::CameraTicket* cameraTicket = mCameraTicket;
    if (cameraTicket) al::endCamera(cameraTicket);
    if (field<u8>(this, 0x5F) != 0) return;
    al::validateClipping(this);
}

TreeA::TreeA(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    field<u8>(this, 0x5D) = 0;
    field<u8>(this, 0x5E) = 0;
    field<u8>(this, 0x5F) = 0;
    mMtxConnector = NULL;
    unk68.x = 0.0f;
    unk68.y = 0.0f;
    unk68.z = 0.0f;
    mInitTrans.x = 0.0f;
    mInitTrans.y = 0.0f;
    mInitTrans.z = 0.0f;
    mInitQuat = *&sead::Quatf::unit;
    mBindSensorPos.x = 0.0f;
    mBindSensorPos.y = 0.0f;
    mBindSensorPos.z = 0.0f;
    unk9C = 0.0f;
    mCameraTicket = NULL;
    unkA4 = 0;
    mCoinNum = 0;
    mAppearedCoinNum = 0;
    mPlayerBinder = new TreeAPlayerBinder(this);
}

bool TreeAPlayerBinder::isClimbing()
{
    bool isClimbState;
    if (!al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvClimb) && !al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvSlideDown) && !al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvTurn) && !al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvJump) && !al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvHandStandStart) && !al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvHandStandTurn)) {
        isClimbState = al::isNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvHandStandEnd);
        if (!isClimbState) return isClimbState;
    }
    isClimbState = true;
    return isClimbState;
}

void TreeANrvWait::execute(al::NerveKeeper* a1)
{
    TreeA* host = (TreeA*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void TreeANrvShake::execute(al::NerveKeeper* a1)
{
    ((TreeA*)a1->mHost)->exeReaction();
}

void TreeANrvRollingAttack::execute(al::NerveKeeper* a1)
{
    ((TreeA*)a1->mHost)->exeReaction();
}
