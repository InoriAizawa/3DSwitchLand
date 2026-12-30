#include "Enemy/BlockDragonParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BlockDragon.hpp"
#include "Enemy/BlockDragonBody.hpp"
#include "Enemy/BlockDragonFunctor.hpp"
#include "Enemy/BlockDragonHead.hpp"
#include "Enemy/BlockDragonQuestionBlock.hpp"
#include "Enemy/BlockDragonTail.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/KillerGeneratorParts.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BlockDragonNrvDown.hpp"
#include "Library/Nerve/BlockDragonNrvMove.hpp"
#include "Library/Nerve/BlockDragonNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/Rope.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

extern s32 data_003BA584;
extern s32 data_003BA588;
extern u8 data_003D6670[];

void BlockDragon::endClipped()
{
    al::LiveActor::endClipped();
    for (s32 i = 0; mBodyParts->mActorNum > i; i++) {
        al::LiveActor* actors = mBodyParts->mActors[i];
        if (vcall<s32>(actors, 0x64) == 0 && actors->mFlags.mIsClipped) actors->endClipped();
    }
}

void BlockDragon::startClipped()
{
    al::LiveActor::startClipped();
    for (s32 i = 0; mBodyParts->mActorNum > i; i++) {
        al::LiveActor* actors = mBodyParts->mActors[i];
        if (vcall<s32>(actors, 0x64) == 0 && !actors->mFlags.mIsClipped) actors->startClipped();
    }
}

void BlockDragon::initAfterPlacement()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f upDir;
    sead::Vector3f startPos;
    sead::Vector3f arrowVec;
    sead::Vector3f vector;
    al::MtxConnector* mtxConnector = new al::MtxConnector();
    mMtxConnector = mtxConnector;
    if (mtxConnector) {
        upDir = *&sead::Vector3f::ey;
        vector.setMul(upDir, 50.0f);
        vector2 = vector;
        vector3.setAdd(mInitTrans, vector2);
        startPos = vector3;
        vector4.setMul(upDir, -450.0f);
        arrowVec = vector4;
        al::attachMtxConnectorToCollision(mMtxConnector, this, startPos, arrowVec);
    }
}

bool BlockDragon::isAllBodyBroken()
{
    s32 isBroken;
    for (s32 i = 1; mBodyParts->mActorNum - 1 > i; i++) {
        al::LiveActor* bodyPart = mBodyParts->mActors[i];
        if (vcall<s32>(bodyPart, 0x64) == 0) {
            isBroken = vcall<s32>(bodyPart, 0x68);
            if (isBroken == 0) return isBroken;
        }
    }
    isBroken = 1;
    return isBroken;
}

void BlockDragon::startDownAllParts()
{
    BlockDragonHead* head = mHead;
    if (!head->isDown()) {
        BlockDragonHead* head2 = mHead;
        head2->startDown();
    }
    BlockDragonTail* tail = mTail;
    if (!tail->isDown()) {
        BlockDragonTail* tail2 = mTail;
        tail2->startDown();
    }
    for (s32 i = 1; mBodyParts->mActorNum - 1 > i; i++) {
        al::LiveActor* actors = mBodyParts->mActors[i];
        if (vcall<s32>(actors, 0x64) == 0) vcall<void>(actors, 0x60);
    }
}

void BlockDragon::startDown()
{
    startDownAllParts();
    al::setNerve(this, &sBlockDragonNrvDown);
}

void BlockDragon::startDamage()
{
    BlockDragonHead* head = mHead;
    if (!head->isDown()) {
        BlockDragonHead* head2 = mHead;
        head2->startDamage();
    }
    BlockDragonTail* tail = mTail;
    if (tail->isDown()) return;
    mTail->startDamage();
}

void BlockDragon::init(const al::ActorInitInfo& info)
{
    sead::Vector3f newShadowSize;
    sead::Vector3f vector3;
    al::FunctorBase startFunctor;
    sead::Vector3f vector2;
    sead::Quatf quat;
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    void* p6;
    al::initExecutorEnemyMovement(this, info);
    al::initNerve(this, &sBlockDragonNrvWait, 0);
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v15 = data_003BA588;
    startFunctor.mFunction = data_003BA584;
    startFunctor.mFunctionAdjustment = v15;
    field<s32>(&startFunctor, 0x0) = (s32)data_003D5D6C;
    startFunctor.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), startFunctor) && al::isNerve(this, &sBlockDragonNrvWait)) al::setNerve(this, &sBlockDragonNrvMove);
    al::tryGetArg0(&mMoveSpeed, info);
    al::tryGetArg1(&mBlockTypes[0], info);
    al::tryGetArg2(&mBlockTypes[1], info);
    al::tryGetArg3(&mBlockTypes[2], info);
    al::tryGetArg4(&mBlockTypes[3], info);
    al::tryGetArg5(&mBlockTypes[4], info);
    al::tryGetArg6(&mBlockTypes[5], info);
    al::tryGetArg7(&mBlockTypes[6], info);
    al::tryGetArg8(&mShadowLength, info);
    al::tryGetTrans(&mInitTrans, info);
    initRailKeeper(info);
    s32 i = 0;
    while (mBlockTypes[i] > 0) {
        s32 blockNum = i + 1;
        i++;
        mBlockNum = blockNum;
        if (i >= 7) break;
    }
    void* partsGroup = operator new(0x14);
    if (partsGroup) {
        new (partsGroup) al::LiveActorGroup("BlockDragonGroup", mBlockNum + 2);
        field<s32>(partsGroup, 0x0) = (s32)data_003D6670;
    }
    mBodyParts = (al::LiveActorGroup*)partsGroup;
    for (s32 j = 0; mBodyParts->mMaxActorNum > j; j++) {
        void* part = NULL;
        if (j == 0) {
            void* head = operator new(0x68);
            if (head) {
                new (head) BlockDragonHead("BlockDragonHead");
                part = head;
            }
            mHead = (BlockDragonHead*)part;
        } else if (mBodyParts->mMaxActorNum - 1 != j) {
            s32 blockType = field<s32>(this, j * 4 + 0x84);
            if (blockType == 1) {
                void* body = operator new(0x6C);
                if (!body) goto L9F;
                new (body) BlockDragonBody("BlockDragonBody");
                p6 = body;
            } else {
                if (blockType > 7) goto L9F;
                void* questionBlock = operator new(0x74);
                if (!questionBlock) goto L9F;
                new (questionBlock) BlockDragonQuestionBlock("BlockDragonQuestionBlock", blockType);
                p6 = questionBlock;
            }
            part = p6;
        } else {
            void* tail = operator new(0x68);
            if (tail) {
                new (tail) BlockDragonTail("BlockDragonTail");
                part = tail;
            }
            mTail = (BlockDragonTail*)part;
        }
    L9F:;
        field<s32>(part, 0x60) = (s32)this;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)part, info);
        al::tryGetQuat(&quat, info);
        al::calcFrontDirByQuat(&frontDir, quat);
        al::setShadowLengthAll((al::LiveActor*)part, mShadowLength);
        sead::Vector3f* shadowSize = al::getShadowSize((al::LiveActor*)part, "Body");
        f32 x83 = shadowSize->x;
        f32 y = shadowSize->y;
        vector2.z = shadowSize->z;
        vector2.x = x83;
        vector2.y = y;
        vector.setMul(vector2, mShadowSizePercent * 0.01f);
        newShadowSize = vector;
        al::setShadowSize((al::LiveActor*)part, "Body", newShadowSize);
        sead::Vector3f* gravity = &al::getGravity((al::LiveActor*)part);
        f32 x91 = -gravity->y;
        f32 x92 = -gravity->z;
        vector3.x = -gravity->x;
        vector3.y = x91;
        vector3.z = x92;
        al::makeQuatFrontUp(al::getQuatPtr((al::LiveActor*)part), frontDir, vector3);
        al::LiveActorGroup* bodyParts = mBodyParts;
        bodyParts->registerActor((al::LiveActor*)part);
    }
    al::LiveActorGroup* bodyParts2 = mBodyParts;
    s32 k = 0;
    mLeadingPart = *bodyParts2->mActors;
    if (bodyParts2->mActorNum > 0) {
        do {
            al::LiveActor* railPart = mBodyParts->mActors[k];
            railPart->initRailKeeper(info);
            f32 x109 = 0.0f;
            f32 railCoord = x109;
            s32 followingPartNum = mBodyParts->mActorNum - k - 1;
            if (followingPartNum > 0) {
                if ((followingPartNum & 1) != 0) railCoord = mPartsInterval + railCoord;
                s32 v68 = followingPartNum >> 1;
                if (v68 != 0) {
                    f32 partsInterval = mPartsInterval;
                    do {
                        x109 = partsInterval + x109;
                        v68--;
                        railCoord = partsInterval + railCoord;
                    } while (v68 != 0);
                }
                railCoord += x109;
            }
            al::calcRailPosAtCoord(&vector3, railPart, railCoord);
            al::moveToNearestRail(railPart, vector3);
            al::resetPosition(railPart);
            k++;
        } while (mBodyParts->mActorNum > k);
    }
    al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
    rp::initItemCoin(this, info, mBodyParts->mActorNum);
    makeActorAppeared();
}

void BlockDragonNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f upDir;
    BlockDragon* host = (BlockDragon*)a1->mHost;
    s32 i = 1;
    if (host->mBodyParts->mActorNum - 1 > 1) {
        for (;;) {
            al::LiveActor* bodyPart = host->mBodyParts->mActors[i];
            s32 isBodyPartDown = vcall<s32>(bodyPart, 0x64);
            if (isBodyPartDown == 0 && vcall<s32>(bodyPart, 0x68) == 0) break;
            i++;
            if (host->mBodyParts->mActorNum - 1 <= i) goto L21;
        }
        for (s32 j = 0; host->mBodyParts->mActorNum > j; j++) {
            al::LiveActor* part = host->mBodyParts->mActors[j];
            s32 isPartDown = vcall<s32>(part, 0x64);
            if (isPartDown == 0) {
                al::moveRail(part, host->mMoveSpeed);
                al::syncRailTrans(part);
                sead::Quatf* partQuat = al::getQuatPtr(part);
                s32 isTurning = al::turnQuatFrontToDir(partQuat, *partQuat, al::getRailDir(part), 0.17453292f);
                sead::Quatf* quatf2 = al::getQuatPtr(part);
                sead::Vector3f* gravity = &al::getGravity(part);
                f32 x29 = -gravity->z;
                f32 x30 = -gravity->y;
                upDir.x = -gravity->x;
                upDir.y = x30;
                upDir.z = x29;
                al::turnQuatUpToDir_001DB67C(quatf2, *quatf2, upDir, 0.17453292f);
                if (isTurning != 0 && vcall<s32>(part, 0x68) == 0) {
                    bool v16 = al::isValidAudioKeeper(part ? &((al::IUseAudioKeeper&)*part) : NULL);
                    if (v16) al::holdSeByName(part ? &((al::IUseAudioKeeper&)*part) : NULL, "SeEmLvBlockDragonTurn", 2);
                }
                al::MtxConnector* mtxConnector = host->mMtxConnector;
                if (mtxConnector) {
                    sead::Vector3f* partTrans = al::getTransPtr(part);
                    mtxConnector->multVec_0026F3A8(partTrans, *partTrans);
                }
            }
        }
        bool isReachedEdge = al::isRailReachedEdge(host->mLeadingPart);
        if (isReachedEdge) {
            bool isLoop = al::isLoopRail(host->mLeadingPart);
            al::LiveActorGroup* bodyParts = host->mBodyParts;
            host->mLeadingPart = isLoop ? bodyParts->mActors[bodyParts->mActorNum - 1] : *bodyParts->mActors;
            for (s32 k = 0; host->mBodyParts->mActorNum > k; k++) {
                al::reverseRail(host->mBodyParts->mActors[k]);
            }
        }
        return;
    }
L21:;
    host->startDownAllParts();
}

BlockDragon::BlockDragon(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMtxConnector = NULL;
    mBodyParts = NULL;
    mBlockNum = 0;
    mPartsInterval = 104.0f;
    mMoveSpeed = 10.0f;
    mLeadingPart = NULL;
    unk84 = 0;
    unk85 = 1;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mInitTrans.x = sead::Vector3f::zero.x;
    mInitTrans.y = y;
    mInitTrans.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mClippingCenter.x = sead::Vector3f::zero.x;
    mClippingCenter.y = y2;
    mClippingCenter.z = z2;
    mShadowLength = 900.0f;
    mShadowSizePercent = 100.0f;
    mBlockTypes[0] = 1;
    mBlockTypes[1] = 1;
    mBlockTypes[3] = 0;
    mBlockTypes[2] = 1;
    mBlockTypes[4] = 0;
    mBlockTypes[5] = 0;
    mBlockTypes[6] = 0;
}

void al::turnQuatUpToDir_001DB67C(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& dir, f32 maxRadian)
{
    sead::Vector3f upDir;
    al::rotateVecByQuat(&upDir, quat, sead::Vector3f::ey);
    al::turnQuatVecToVec(outQuat, quat, upDir, dir, maxRadian);
}

void BlockDragonNrvWait::execute(al::NerveKeeper* a1)
{

}
