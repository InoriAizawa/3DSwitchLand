#include "MapObj/SwingNeedleRoller.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Hoppun.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/Wanwan.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ChildHitActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SwingNeedleRollerNrvSwing.hpp"
#include "Library/Nerve/SwingNeedleRollerNrvWaitSwitch.hpp"
#include "Library/Nerve/SwingSpikeNrvSwing.hpp"
#include "Library/Nerve/SwingSpikeNrvWaitSwitch.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/ObjectDataByml.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/Chain.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/SwingNeedleRollerFunctor.hpp"
#include "MapObj/SwingSpike.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern u8 data_003BF4A4[];

void SwingSpike::startByStageSwitch()
{
    if (!al::isNerve(this, &sSwingSpikeNrvWaitSwitch)) return;
    al::setNerve(this, &sSwingSpikeNrvSwing);
}

bool SwingNeedleRoller::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v2;
    if (!al::isMsgPlayerInvincibleTouch(msg)) {
        if ((!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsg9(msg) && !al::isMsgPlayerStatueTouch(msg)) || !al::isHitCylinderSensor(other, self, mSideDir, 30.0f)) {
            if (!al::isMsgPlayerFireBallAttack(msg)) {
                if (!al::isMsgKickKouraBreak(msg)) {
                    v2 = al::isMsgPlayerBoomerangBreak(msg);
                    if (!v2) return v2;
                }
                return al::isHitCylinderSensor(other, self, mSideDir, 30.0f);
            }
            v2 = al::isHitCylinderSensor(other, self, mSideDir, 30.0f);
            if (!v2) return v2;
            rp::startHitReactionAttackerByMsg(msg, self, other);
        } else {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            breakAll();
        }
        return true;
    }
    breakAll();
    v2 = true;
    return v2;
}

void SwingNeedleRoller::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isHitCylinderSensor(other, self, mSideDir, 30.0f)) return;
    al::sendMsgEnemyAttack(other, self);
}

void SwingNeedleRoller::initAfterPlacement()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 b28[2];
    sead::Vector3f vector;
    if (mIsSearchGround) {
        ChildHitActor* roller = mRoller;
        field<s32>(b28, 0x0) = (s32)data_003D74A4;
        field<s32>(b28, 0x4) = (s32)roller;
        vector.setMul(sead::Vector3f::ey, -mLength - 50.0f);
        vector2 = vector;
        if (al::getFirstPolyOnArrow(&vector3, NULL, al::getTrans(this), vector2, (al::CollisionPartsFilterBase*)b28, NULL)) mGroundHeight = vector3.y + 50.0f;
    }
}

void SwingNeedleRoller::init(const al::ActorInitInfo& info)
{
    const char* archiveName;
    const char* objectName;
    al::FunctorBase functorBase;
    al::tryGetArg7(&mLength, info);
    s32 chainNumHalf = toInt((mLength + 30.0f) * 0.016666668f) - 1;
    if (chainNumHalf <= 0) chainNumHalf = 1;
    s32 chainNum = chainNumHalf << 1;
    al::initSubActorKeeper(this, info, NULL, chainNum + 1);
    al::initActorWithArchiveName(this, info, "SwingNeedleRoller", NULL);
    al::initNerve(this, &sSwingNeedleRollerNrvSwing, 0);
    void* p = operator new(0x14);
    if (p) {
        new (p) al::LiveActorGroup("\215\275\203\212\203\130\203\147" /* 鎖リスト */, chainNum);
        field<s32>(p, 0x0) = (s32)data_003D664C;
    }
    mChainGroup = (al::LiveActorGroup*)p;
    for (s32 i = 0; i < chainNum; i++) {
        Chain* chain_ = new Chain("\215\275" /* 鎖 */, "WanwanChain", "SwingNeedleRoller");
        al::initCreateActorNoPlacementInfo((al::LiveActor*)chain_, info);
        al::LiveActorGroup* chainGroup = mChainGroup;
        chainGroup->registerActor((al::LiveActor*)chain_);
        al::registerSubActorSyncClipping(this, (al::LiveActor*)chain_);
    }
    sead::Quatf* quatf = &al::getQuat(this);
    mBaseQuat.x = quatf->x;
    mBaseQuat.y = quatf->y;
    mBaseQuat.z = quatf->z;
    mBaseQuat.w = quatf->w;
    mSwingMovement = new al::SwingMovement(info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mGroundHeight = vector3f->y - mLength;
    if (al::tryGetArg6(&mGroundHeight, info)) {
        if (!(mGroundHeight <= 0.0f)) {
            sead::Vector3f* vector3f2 = &al::getTrans(this);
            mGroundHeight = vector3f2->y - mGroundHeight;
            mIsSearchGround = false;
        } else {
            sead::Vector3f* vector3f3 = &al::getTrans(this);
            mGroundHeight = vector3f3->y - mLength;
        }
    }
    al::tryGetArg5(&mChainOffset, info);
    al::calcFrontDirByQuat(&mFrontDir, mBaseQuat);
    al::calcSideDirByQuat(&mSideDir, mBaseQuat);
    objectName = "";
    al::tryGetObjectName(&objectName, info);
    archiveName = "NeedleRoller";
    mRollerLength = 400.0f;
    al::ByamlIter byamlIter(al::getObjectDataByml("SwingNeedleRoller", "RollerParam"));
    al::ByamlIter rollerIter;
    if (byamlIter.tryGetIterByKey(&rollerIter, objectName)) {
        rollerIter.tryGetStringByKey(&archiveName, "ArcName");
        rollerIter.tryGetFloatByKey(&mRollerLength, "Length");
    }
    mChainRootLeft = new al::LiveActor("\215\252\226\173\203\202\203\146\203\213[\215\266]" /* 根本モデル[左] */);
    al::initActorWithArchiveName(mChainRootLeft, info, "ChainHead", NULL);
    al::LiveActor* chainRootLeft = mChainRootLeft;
    chainRootLeft->appear();
    mChainRootRight = new al::LiveActor("\215\252\226\173\203\202\203\146\203\213[\211\105]" /* 根本モデル[右] */);
    al::initActorWithArchiveName(mChainRootRight, info, "ChainHead", NULL);
    al::LiveActor* chainRootRight = mChainRootRight;
    chainRootRight->appear();
    ChildHitActor* newRoller = new ChildHitActor("\203\147\203\121\203\215\201\133\203\213\225\224\225\252" /* トゲロール部分 */, this);
    mRoller = newRoller;
    field<u8>(newRoller, 0x64) = 0;
    al::initChildActorWithArchiveNameNoPlacementInfo(mRoller, info, archiveName, NULL);
    al::initJointLocalXRotator(mRoller, &mRollerRotateDegree, archiveName);
    al::setQuat(mRoller, mBaseQuat);
    al::setHitSensorPosPtr(this, "Damage", al::getTransPtr(mRoller));
    al::setSensorRadius(this, "Damage", mRollerLength * 0.5f - 25.0f);
    al::invalidateClipping(mRoller);
    al::registerSubActorSyncClipping(this, mRoller);
    copy<2>(&functorBase.mFunction, (void*)data_003BF4A4);
    field<s32>(&functorBase, 0x0) = (s32)data_003D5D0C;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) al::setNerve(this, &sSwingNeedleRollerNrvWaitSwitch);
    updatePose();
    ChildHitActor* roller = mRoller;
    roller->appear();
    rp::initItemCountUpCoin(this, info, 1);
    f32 rollerLength = mRollerLength;
    f32 length = mLength;
    al::setClippingInfo(this, NULL, __builtin_sqrtf(rollerLength * rollerLength * 0.25f + length * length));
    al::trySyncStageSwitchAppear(this);
}

void SwingNeedleRoller::breakAll()
{
    sead::Vector3f vector;
    s32 actorNum = mChainGroup->mActorNum;
    for (s32 i = 0; i < actorNum; i++) {
        al::LiveActor* actors = mChainGroup->mActors[i];
        f32 angle = (al::getRandom(-20.0f, 20.0f) + (f32)i * 72.0f) * 0.017453292f;
        f32 velocityX = cosF(angle) * 5.0f;
        f32 velocityZ = sinF(angle) * -5.0f;
        vector.x = velocityX;
        vector.y = 35.0f;
        vector.z = velocityZ;
        ((Chain*)actors)->startBreak(vector);
    }
    al::startHitReactionBreak(mRoller);
    al::startHitReactionBreak(mChainRootLeft);
    al::LiveActor* chainRootLeft = mChainRootLeft;
    chainRootLeft->kill();
    al::startHitReactionBreak(mChainRootRight);
    al::LiveActor* chainRootRight = mChainRootRight;
    chainRootRight->kill();
    rp::appearCountUpCoin(this, al::getTrans(mRoller));
    ChildHitActor* roller = mRoller;
    roller->getAudioKeeper()->update();
    ChildHitActor* roller2 = mRoller;
    roller2->kill();
    kill();
}

void SwingNeedleRollerNrvSwing::execute(al::NerveKeeper* a1)
{
    ((SwingNeedleRoller*)a1->mHost)->exeSwing();
}

SwingNeedleRoller::SwingNeedleRoller(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    f32 y;
    f32 z;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mBaseQuat.x = sead::Quatf::unit.x;
    mBaseQuat.y = x5;
    mBaseQuat.z = x6;
    mBaseQuat.w = x7;
    mSwingMovement = NULL;
    mRoller = NULL;
    mChainRootLeft = NULL;
    mChainRootRight = NULL;
    mChainGroup = NULL;
    y = sead::Vector3f::ex.y;
    z = sead::Vector3f::ex.z;
    mSideDir.x = sead::Vector3f::ex.x;
    mSideDir.y = y;
    mSideDir.z = z;
    f32 x8 = sead::Vector3f::ez.x;
    f32 y2 = sead::Vector3f::ez.y;
    f32 z2 = sead::Vector3f::ez.z;
    mRollerRotateDegree = 0.0f;
    mRollerRotateSpeed = 0.0f;
    mChainOffset = 0.0f;
    mFrontDir.x = x8;
    mFrontDir.y = y2;
    mFrontDir.z = z2;
    mLength = 500.0f;
    mRollerLength = 400.0f;
    mIsOnGround = false;
    mIsSearchGround = true;
}

void SwingNeedleRollerNrvWaitSwitch::execute(al::NerveKeeper* a1)
{
    ((SwingNeedleRoller*)a1->mHost)->updatePose();
}

void SwingNeedleRoller::updatePose()
{
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f rollerMove;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f downDir;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f sideOffset;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f upDir;
    sead::Quatf quatf;
    sead::Vector3f chainVec;
    sead::Vector3f chainTrans;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f prevRollerTrans;
    al::setQuatRotatedXDirDegree(this, mBaseQuat, mSwingMovement->mAngle);
    sead::Quatf* quatf2 = &al::getQuat(this);
    f32 x9 = quatf2->x;
    f32 y = quatf2->y;
    f32 z = quatf2->z;
    quatf.w = quatf2->w;
    quatf.x = x9;
    quatf.y = y;
    quatf.z = z;
    al::calcUpDirByQuat(&upDir, this);
    downDir.x = -upDir.x;
    downDir.y = -upDir.y;
    downDir.z = -upDir.z;
    sead::Vector3f* vector3f = &al::getTrans(mRoller);
    f32 x14 = vector3f->x;
    f32 y2 = vector3f->y;
    prevRollerTrans.z = vector3f->z;
    prevRollerTrans.x = x14;
    prevRollerTrans.y = y2;
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    vector4.setMul(downDir, mLength);
    vector6 = vector4;
    vector8.setAdd(*vector3f2, vector6);
    vector5 = vector8;
    al::setTrans(mRoller, vector5);
    sead::Vector3f* vector3f3 = &al::getTrans(mRoller);
    if (!(vector3f3->y < mGroundHeight)) {
        f32 rollerRotateSpeed = mRollerRotateSpeed;
        f32 rotateDegree = mRollerRotateDegree + rollerRotateSpeed;
        mIsOnGround = false;
        mRollerRotateDegree = rotateDegree;
        mRollerRotateSpeed = rollerRotateSpeed * 0.96f;
    } else {
        rollerMove.setSub(al::getTrans(mRoller), prevRollerTrans);
        f32 rotateSpeed = (mFrontDir.x * rollerMove.x + mFrontDir.y * rollerMove.y + mFrontDir.z * rollerMove.z) * 0.012732395f * 57.295776f;
        mRollerRotateSpeed = rotateSpeed;
        mRollerRotateDegree += rotateSpeed;
        al::getTransPtr(mRoller)->y = mGroundHeight;
        mIsOnGround = true;
    }
    sead::Vector3f* vector3f4 = &al::getTrans(mRoller);
    vector12.setSub(*vector3f4, al::getTrans(this));
    chainVec = vector12;
    s32 actorNum = mChainGroup->mActorNum;
    s32 chainNumHalf = (s32)(actorNum + ((u32)actorNum >> 0x1F)) >> 1;
    vector13.setMul(mSideDir, mRollerLength * 0.5f - 20.0f + mChainOffset);
    sideOffset = vector13;
    for (s32 i = 0; chainNumHalf > i; i++) {
        al::LiveActor** actors = mChainGroup->mActors;
        al::LiveActor* actors2 = actors[i + chainNumHalf];
        al::LiveActor* actors3 = actors[i];
        vector.setMul(chainVec, (f32)(i + 1) / (f32)(chainNumHalf + 1));
        vector2 = vector;
        vector3.setAdd(al::getTrans(this), vector2);
        chainTrans = vector3;
        vector7.setAdd(chainTrans, sideOffset);
        vector14 = vector7;
        al::setTrans(actors3, vector14);
        vector10.setSub(chainTrans, sideOffset);
        vector15 = vector10;
        al::setTrans(actors2, vector15);
    }
    al::setQuat(mChainRootLeft, quatf);
    vector16.setAdd(al::getTrans(this), sideOffset);
    vector9 = vector16;
    al::setTrans(mChainRootLeft, vector9);
    al::setQuat(mChainRootRight, quatf);
    vector17.setSub(al::getTrans(this), sideOffset);
    vector11 = vector17;
    al::setTrans(mChainRootRight, vector11);
}
