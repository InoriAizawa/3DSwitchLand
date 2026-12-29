#include "MapObj/SwingSpike.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/SwingSpikeHead.hpp"
#include "Enemy/Wanwan.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SwingSpikeNrvBreak.hpp"
#include "Library/Nerve/SwingSpikeNrvSwing.hpp"
#include "Library/Nerve/SwingSpikeNrvWaitSwitch.hpp"
#include "Library/Nerve/SwitchRotateMapPartsNrvMove.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sound/SeStartWithPitch.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/Chain.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/SwingSpikeFunctor.hpp"
#include "MapObj/SwitchRotateMapParts.hpp"
#include "MapObj/SwitchSlideMapParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern u8 data_003BF4FC[];

bool SwingSpike::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector;
    if (al::isNerve(this, &sSwingSpikeNrvSwing)) {
        if (al::isMsgPlayerFireBallAttack(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            return true;
        }
        if (!al::isMsgPlayerBoomerangBreak(msg) && !al::isMsgKickKouraBreak(msg)) {
            if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsg9(msg) && !al::isMsgPlayerStatueTouch(msg)) return false;
            al::startHitReactionBlowHit(mHead, other, self);
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::BreakModel* headBreakModel = mHeadBreakModel;
            headBreakModel->appear();
            s32 actorNum = mChainGroup->mActorNum;
            for (s32 i = 0; i < actorNum; i++) {
                al::LiveActor* actors = mChainGroup->mActors[i];
                f32 angle = (al::getRandom(-20.0f, 20.0f) + (f32)i * 72.0f) * 0.017453292f;
                f32 velocityX = cosF(angle) * 20.0f;
                f32 velocityZ = sinF(angle) * -20.0f;
                vector.x = velocityX;
                vector.y = 15.0f;
                vector.z = velocityZ;
                ((Chain*)actors)->startBreak(vector);
            }
            al::setNerve(this, &sSwingSpikeNrvBreak);
            if (al::isMsgPlayerInvincibleAttack(msg)) return false;
        }
        return true;
    }
    return false;
}

void SwingSpike::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sSwingSpikeNrvSwing)) return;
    al::sendMsgEnemyAttack(other, self);
}

void SwingSpike::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::tryGetArg3(&mLength, info);
    s32 chainNum = toInt((mLength - 300.0f + 50.0f) * 0.01f) - 1;
    if (chainNum <= 0) chainNum = 1;
    al::initSubActorKeeper(this, info, NULL, chainNum);
    al::initActorWithArchiveName(this, info, "SwingSpike", NULL);
    al::initNerve(this, &sSwingSpikeNrvSwing, 0);
    sead::Quatf* quatf = &al::getQuat(this);
    mBaseQuat.x = quatf->x;
    mBaseQuat.y = quatf->y;
    mBaseQuat.z = quatf->z;
    mBaseQuat.w = quatf->w;
    mSwingMovement = new al::SwingMovement(info);
    void* p3 = operator new(0x14);
    if (p3) {
        new (p3) al::LiveActorGroup("\215\275\203\212\203\130\203\147" /* 鎖リスト */, chainNum);
        field<s32>(p3, 0x0) = (s32)data_003D664C;
    }
    mChainGroup = (al::LiveActorGroup*)p3;
    for (s32 i = 0; i < chainNum; i++) {
        Chain* chain_ = new Chain("\215\275" /* 鎖 */, "SwingSpikeChain", NULL);
        al::initCreateActorNoPlacementInfo((al::LiveActor*)chain_, info);
        al::LiveActorGroup* chainGroup = mChainGroup;
        chainGroup->registerActor((al::LiveActor*)chain_);
        al::registerSubActorSyncClipping(this, (al::LiveActor*)chain_);
    }
    SwingSpikeHead* newHead = new SwingSpikeHead(this);
    mHead = newHead;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)newHead, info);
    void* p7 = operator new(0x70);
    void* p8 = p7;
    if (p8) {
        SwingSpikeHead* head = mHead;
        new (p8) al::BreakModel(this, "\223\123\213\205\211\363\202\352\203\202\203\146\203\213" /* 鉄球壊れモデル */, "SwingSpikeBreak", head->getBaseMtx(), "Break");
        p7 = p8;
    }
    mHeadBreakModel = (al::BreakModel*)p7;
    vcall<void>(p7, 0x4, (s32)&info);
    mChainRootModel = new al::LiveActor("\215\252\226\173\203\202\203\146\203\213" /* 根本モデル */);
    al::initActorWithArchiveName(mChainRootModel, info, "ChainHead", NULL);
    al::LiveActor* chainRootModel = mChainRootModel;
    chainRootModel->appear();
    updatePose();
    rp::initItemCountUpCoin(this, info, 3);
    al::setClippingInfo(this, NULL, mLength + 50.0f);
    copy<2>(&functorBase.mFunction, (void*)data_003BF4FC);
    field<s32>(&functorBase, 0x0) = (s32)data_003D5AAC;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) al::setNerve(this, &sSwingSpikeNrvWaitSwitch);
    al::trySyncStageSwitchAppear(this);
}

void SwingSpikeNrvSwing::execute(al::NerveKeeper* a1)
{
    SwingSpike* host = (SwingSpike*)a1->mHost;
    host->mSwingMovement->updateNerve();
    host->updatePose();
    f32 angle = host->mSwingMovement->mAngle;
    if (angle >= -9.0f) {
        f32 prevAngle = host->mPrevAngle;
        if ((u32)(s32)(s32)0xC1100000 < (u32)bits(prevAngle)) {
            f32 angleDiff = angle - prevAngle;
            if (!(angleDiff > 0.0f)) angleDiff = -angleDiff;
            al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjIronBallSwing", 0.6f + angleDiff * 0.11111111f, 1.0f);
            goto L36;
        }
    }
    if (angle < 9.0f) {
        f32 prevAngle2 = host->mPrevAngle;
        if (prevAngle2 >= 9.0f) {
            f32 angleDiff2 = angle - prevAngle2;
            if (!(0.0f < angleDiff2)) angleDiff2 = -angleDiff2;
            al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjIronBallSwingBack", 0.6f + angleDiff2 * 0.11111111f, 1.0f);
        }
    }
L36:;
    host->mPrevAngle = angle;
}

SwingSpike::SwingSpike(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mBaseQuat.x = sead::Quatf::unit.x;
    mBaseQuat.y = x5;
    mBaseQuat.z = x6;
    mBaseQuat.w = x7;
    mSwingMovement = NULL;
    mChainGroup = NULL;
    mHead = NULL;
    mHeadBreakModel = NULL;
    mChainRootModel = NULL;
    mLength = 800.0f;
    mPrevAngle = 0.0f;
}

void SwitchSlideMapParts::resetByStageSwitch()
{
    if (al::isNerve(this, (al::Nerve*)&sSwitchSlideMapPartsNrvStop)) return;
    mMoveOffset = mMoveDistance;
    sead::Quatf* quatf = &al::getQuat(this);
    al::setTransOffsetLocalDir(this, *quatf, mStartTrans, mMoveAxis, mMoveOffset);
    al::resetPosition(this);
    al::startNerveAction(this, "Stop");
}

void SwitchSlideMapParts::startOnByStageSwitch()
{
    al::startNerveAction(this, "MoveSign");
    al::invalidateClipping(this);
    mIsSwitchOn = true;
}

void SwitchSlideMapParts::startOffByStageSwitch()
{
    al::startNerveAction(this, "MoveSign");
    al::invalidateClipping(this);
    mIsSwitchOn = false;
}

void SwitchRotateMapParts::startOnByStageSwitch()
{
    al::setNerve(this, &sSwitchRotateMapPartsNrvMove);
    al::invalidateClipping(this);
    mIsSwitchOn = true;
}

void SwitchRotateMapPartsNrvMove::execute(al::NerveKeeper* a1)
{
    ((SwitchRotateMapParts*)a1->mHost)->exeMove();
}

void SwitchRotateMapParts::startOffByStageSwitch()
{
    al::setNerve(this, &sSwitchRotateMapPartsNrvMove);
    al::invalidateClipping(this);
    mIsSwitchOn = false;
}

void SwingSpikeNrvWaitSwitch::execute(al::NerveKeeper* a1)
{
    ((SwingSpike*)a1->mHost)->updatePose();
}

void SwingSpike::updatePose()
{
    sead::Vector3f vector8;
    sead::Vector3f downDir;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f upDir;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::setQuatRotatedXDirDegree(this, mBaseQuat, mSwingMovement->mAngle);
    al::getQuat(this);
    al::calcUpDirByQuat(&upDir, this);
    downDir.x = -upDir.x;
    downDir.y = -upDir.y;
    downDir.z = -upDir.z;
    sead::Quatf* quatf2 = &al::getQuat(this);
    al::setQuat(mChainRootModel, *quatf2);
    sead::Vector3f* vector3f = &al::getTrans(this);
    al::setTrans(mChainRootModel, *vector3f);
    sead::Quatf* quatf3 = &al::getQuat(this);
    al::setQuat(mHead, *quatf3);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    vector5.setMul(downDir, mLength - 150.0f);
    vector6 = vector5;
    vector8.setAdd(*vector3f2, vector6);
    vector = vector8;
    al::setTrans(mHead, vector);
    s32 actorNum = mChainGroup->mActorNum;
    f32 chainInterval = (mLength - 300.0f) / (f32)(actorNum + 1);
    for (s32 i = 0; actorNum > i; i++) {
        al::LiveActor* actors = mChainGroup->mActors[i];
        al::setQuat(actors, al::getQuat(this));
        vector2.setMul(downDir, (f32)(i + 1) * chainInterval);
        vector3 = vector2;
        vector7.setAdd(al::getTrans(this), vector3);
        vector4 = vector7;
        al::setTrans(actors, vector4);
    }
}

void SwingSpikeNrvBreak::execute(al::NerveKeeper* a1)
{
    SwingSpike* host = (SwingSpike*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjIronBallBreak");
        rp::appearCountUpCoinThreeThunk(host, al::getTrans(host->mHead));
        SwingSpikeHead* head = host->mHead;
        head->kill();
        al::LiveActor* chainRootModel = host->mChainRootModel;
        chainRootModel->kill();
        host->kill();
    }
}
