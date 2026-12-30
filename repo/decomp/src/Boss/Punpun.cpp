#include "Boss/JointChainNode.hpp"

#include "Boss/JointChain.hpp"
#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunStateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleVs1.hpp"
#include "Boss/PunpunStateBattleVs2.hpp"
#include "Boss/PunpunStateBattleVs4.hpp"
#include "Boss/PunpunStateDemoAppear.hpp"
#include "Boss/PunpunStateDown.hpp"
#include "Enemy/GororiParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/Joint/JointChainDelegate.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Model/JointControllerCallback.hpp"
#include "Library/Model/JointWorldMtx.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunNrvBattle.hpp"
#include "Library/Nerve/PunpunNrvBattleEnd.hpp"
#include "Library/Nerve/PunpunNrvDemo.hpp"
#include "Library/Nerve/PunpunNrvDemoAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/SkeletonUpdater.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchDeadOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003C04BC[];

void al::ModelCtr::calcSkeleton(bool isForced)
{
    if (!al::isExistModelSkeleton(mGfxModel)) return;
    nw::gfx::Skeleton* skeleton = al::getModelSkeleton(mGfxModel);
    if (isForced) skeleton->mIsCalculated = false;
    if (!skeleton->mIsCalculated) {
        mSkeletonUpdater->updateSkeleton(skeleton, mWorldMatrixUpdater);
        skeleton->mIsCalculated = true;
    }
    sead::Matrix34f* matrix34f = al::getSceneCameraViewMtxPtr();
    al::setGfxModelWorldMtx(mGfxModel, matrix34f);
}

PunpunStateBattle* Punpun::createStateBattle(const al::ActorInitInfo& info)
{
    const char* objectName;
    void* state;
    if (!al::isObjectName(info, "Punpun")) {
        if (!al::isObjectName(info, "PunpunVs2")) {
            if (!al::isObjectName(info, "PunpunVs4")) {
                objectName = "";
                al::tryGetObjectName(&objectName, info);
                return NULL;
            }
            state = operator new(0x44);
            if (state) {
                new (state) PunpunStateBattleVs4(this, info);
                return (PunpunStateBattle*)state;
            }
        } else {
            state = operator new(0x44);
            if (state) {
                new (state) PunpunStateBattleVs2(this, info);
                return (PunpunStateBattle*)state;
            }
        }
    } else {
        state = new PunpunStateBattleVs1(this, info);
    }
    return (PunpunStateBattle*)state;
}

bool Punpun::endBattleCamera()
{
    s32 defaultCamera = (s32)mDefaultCamera;
    if (defaultCamera != 0) {
        al::endCamera((al::CameraTicket*)defaultCamera);
        defaultCamera = 1;
    }
    return defaultCamera;
}

sead::PtrArrayImpl* Punpun::createBoomerangs(const al::ActorInitInfo& info, f32 distance)
{
    void* boomerangArray;
    void* p = operator new(0x18);
    if (!p) {
        boomerangArray = NULL;
    } else {
        rp::constructBoomerangArray((sead::PtrArrayImpl*)p);
        boomerangArray = p;
    }
    rp::addBoomerang((sead::PtrArrayImpl*)boomerangArray, createBoomerang(info, "\203\165\201\133\203\201\203\211\203\2231\215\206" /* ブーメラン1号 */, (sead::PtrArrayImpl*)boomerangArray, distance));
    rp::addBoomerang((sead::PtrArrayImpl*)boomerangArray, createBoomerang(info, "\203\165\201\133\203\201\203\211\203\2232\215\206" /* ブーメラン2号 */, (sead::PtrArrayImpl*)boomerangArray, distance));
    bool isVs3 = al::isObjectName(info, "PunpunVs3");
    if (isVs3 || al::isObjectName(info, "PunpunVs4")) rp::addBoomerang((sead::PtrArrayImpl*)boomerangArray, createBoomerang(info, "\203\165\201\133\203\201\203\211\203\2233\215\206" /* ブーメラン3号 */, (sead::PtrArrayImpl*)boomerangArray, distance));
    rp::registerPopCoin((al::LiveActor*)boomerangArray, "\203\165\201\133\203\201\203\211\203\223\203\172\203\213\203\137" /* ブーメランホルダ */, info, 3);
    al::initSubActorKeeperNoFile(this, info, field<s32>(boomerangArray, 0x0));
    s32 boomerangNum = field<s32>(boomerangArray, 0x0);
    for (s32 i = 0; boomerangNum > i; i++) {
        al::registerSubActorSyncClipping(this, (u32)boomerangNum > (u32)i ? (al::LiveActor*)field<s32>(field<s32>(boomerangArray, 0x8), i * 4) : NULL);
        boomerangNum = field<s32>(boomerangArray, 0x0);
    }
    return (sead::PtrArrayImpl*)boomerangArray;
}

sead::PtrArrayImpl* rp::constructBoomerangArray(sead::PtrArrayImpl* array)
{
    array->mPtrNum = 0;
    array->mPtrNumMax = 0;
    array->mPtrs = NULL;
    array->setBuffer(3, (u8*)array + 0xC);
    return array;
}

s32 al::ModelKeeper::getParentJointIndex(s32 jointIndex)
{
    S_0025C74C_C* s_0025C74C_C = mModelCtr->unkC;
    if (s_0025C74C_C && (0x40000092 & ~field<s32>(s_0025C74C_C, 0x0)) != 0) s_0025C74C_C = NULL;
    s32 bone = 0;
    s32 v2 = field<s32>(s_0025C74C_C, 0xE0);
    s32 v3 = (s32)(v2 != 0 ? (u8*)s_0025C74C_C + v2 + 0xE0 : (u8*)(void*)bone);
    s32 v4 = field<s32>(v3, 0x1C);
    s32 dict = v4 != 0 ? v3 + v4 + 0x1C : bone;
    if (dict == 0) {
        bone = 0;
    } else {
        s32 dictEntry = dict + (jointIndex << 4);
        s32 v7 = field<s32>(dictEntry, 0x28);
        if (v7 != 0) bone = v7 + dictEntry + 0x28;
    }
    return field<s32>(bone, 0xC);
}

void Punpun::calcAnim()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::JointChainNode* nodes;
    al::JointChainNode* nodes2;
    al::JointChainNode* nodes3;
    al::LiveActor::calcAnim();
    al::JointChain* hair = mHair;
    s32 nodeNum = hair->mNodeNum;
    for (s32 i = 0; i < nodeNum - 1; i++) {
        if ((u32)hair->mNodeNum <= (u32)i) {
            nodes = hair->mNodes;
        } else {
            s32 capacity = hair->mCapacity;
            s32 nodeIndex = hair->mHead + i;
            if (capacity <= nodeIndex) nodeIndex -= capacity;
            nodes = &hair->mNodes[nodeIndex];
        }
        vector.setSub(nodes->mTargetTrans, nodes->mTrans);
        vector2 = vector;
        vector4.setMul(vector2, hair->mPullRate);
        vector3 = vector4;
        nodes->mVelocity.setAdd(nodes->mVelocity, vector3);
        nodes->mVelocity.setMul(nodes->mVelocity, hair->mVelocityScale);
        nodes->mTrans.setAdd(nodes->mTrans, nodes->mVelocity);
    }
    s32 nodeNum2 = hair->mNodeNum;
    if ((u32)nodeNum2 <= (u32)(nodeNum - 1)) {
        nodes2 = hair->mNodes;
    } else {
        s32 capacity2 = hair->mCapacity;
        s32 lastIndex = nodeNum + hair->mHead - 1;
        if (capacity2 <= lastIndex) lastIndex -= capacity2;
        nodes2 = &hair->mNodes[lastIndex];
    }
    sead::Vector3f* vector3f = &nodes2->mTrans;
    if ((u32)nodeNum2 <= (u32)(nodeNum - 1)) {
        nodes3 = hair->mNodes;
    } else {
        s32 capacity3 = hair->mCapacity;
        s32 v5 = nodeNum + hair->mHead - 1;
        if (capacity3 <= v5) v5 -= capacity3;
        nodes3 = &hair->mNodes[v5];
    }
    vector3f->x = nodes3->mTargetTrans.x;
    vector3f->y = nodes3->mTargetTrans.y;
    vector3f->z = nodes3->mTargetTrans.z;
    hair->mIsCalculating = true;
    hair->mModelKeeper->mModelCtr->calcSkeleton(true);
    hair->mIsCalculating = false;
}

void al::JointChain::addJoint(s32 jointIndex)
{
    sead::Matrix34f* jointMtx = mModelKeeper->getJointMtx(jointIndex);
    f32 m = jointMtx->m[0][3];
    f32 m2 = jointMtx->m[1][3];
    f32 m3 = jointMtx->m[2][3];
    s32 nodeNum = mNodeNum;
    s32 capacity = mCapacity;
    if (nodeNum < capacity) {
        mNodeNum = nodeNum + 1;
        s32 v = nodeNum + mHead;
        if (v >= capacity) v -= capacity;
        al::JointChainNode* jointChainNode = &mNodes[v];
        jointChainNode->mJointIndex = jointIndex;
        jointChainNode->mTrans.x = m;
        jointChainNode->mTrans.y = m2;
        jointChainNode->mTrans.z = m3;
        jointChainNode->mVelocity.x = 0.0f;
        jointChainNode->mVelocity.y = 0.0f;
        jointChainNode->mVelocity.z = 0.0f;
        jointChainNode->mTargetTrans.x = m;
        jointChainNode->mTargetTrans.y = m2;
        jointChainNode->mTargetTrans.z = m3;
        jointChainNode->mMtx = jointMtx;
    }
}

bool al::JointChain::calcJointMtx(sead::Matrix34f* mtx, s32 jointIndex)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Quatf quatf2;
    sead::Quatf quatf;
    sead::Vector3f vector;
    al::JointChainNode* jointChainNode;
    s32 nodeNum = mNodeNum;
    s32 i = 1;
    if (nodeNum > 1) {
        al::JointChainNode* nodes = mNodes;
        for (;;) {
            if ((u32)nodeNum <= (u32)i) {
                jointChainNode = nodes;
            } else {
                s32 capacity = mCapacity;
                s32 v = mHead + i;
                if (capacity <= v) v -= capacity;
                jointChainNode = &nodes[v];
            }
            if (jointChainNode->mJointIndex == jointIndex) break;
            i++;
            if (nodeNum <= i) return false;
        }
        s32 v2 = i - 1;
        if ((u32)nodeNum > (u32)v2) {
            s32 capacity2 = mCapacity;
            s32 v3 = v2 + mHead;
            if (capacity2 <= v3) v3 -= capacity2;
            nodes = &nodes[v3];
        }
        vector2.x = mtx->m[0][0];
        vector2.y = mtx->m[1][0];
        vector2.z = mtx->m[2][0];
        if (mIsCalculating) {
            vector3 = nodes->mTrans;
            vector3.setSub(vector3, jointChainNode->mTrans);
            al::normalizeOrZero(&vector3);
            makeQuat(&quatf2, mtx);
            al::turnQuatVecToVec(&quatf, quatf2, vector2, vector3, 360.0f);
            makeRotation(mtx, &quatf);
            mtx->m[0][3] = jointChainNode->mTrans.x;
            mtx->m[1][3] = jointChainNode->mTrans.y;
            mtx->m[2][3] = jointChainNode->mTrans.z;
            return true;
        }
        jointChainNode->mTargetTrans.x = mtx->m[0][3];
        jointChainNode->mTargetTrans.y = mtx->m[1][3];
        jointChainNode->mTargetTrans.z = mtx->m[2][3];
        if (i == 1) {
            vector5 = jointChainNode->mTargetTrans;
            vector.setMul(vector2, 30.0f);
            vector4 = vector;
            vector5.setAdd(vector5, vector4);
            nodes->mTargetTrans = vector5;
        }
    }
    return false;
}

al::JointChainNode::JointChainNode()
{
    mJointIndex = -1;
    mTrans.x = 0.0f;
    mTrans.y = 0.0f;
    mTrans.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTargetTrans.x = 0.0f;
    mTargetTrans.y = 0.0f;
    mTargetTrans.z = 0.0f;
    mMtx = NULL;
}

al::JointChain::JointChain(al::ModelKeeper* modelKeeper, s32 nodeNumMax)
{
    mNodes = NULL;
    mCapacity = 0;
    mHead = 0;
    mNodeNum = 0;
    mVelocityScale = 0.0f;
    mPullRate = 0.2f;
    mBrakeRate = 0.25f;
    mModelKeeper = modelKeeper;
    mIsCalculating = false;
    if (nodeNumMax > 0) {
        void* nodeBuffer = allocFromHeap(nodeNumMax * 0x2C, NULL, 4);
        if (nodeBuffer) constructArray(nodeBuffer, (void*)&construct<al::JointChainNode>, 0x2C, nodeNumMax);
        if (nodeBuffer) {
            mNodeNum = 0;
            mNodes = (al::JointChainNode*)nodeBuffer;
            mCapacity = nodeNumMax;
            mHead = 0;
        }
    }
    s32 nodeNum = mNodeNum;
    if (nodeNum < mCapacity) {
        mNodeNum = nodeNum + 1;
        s32 capacity = mCapacity;
        s32 v3 = nodeNum + mHead;
        if (v3 >= capacity) v3 -= capacity;
        al::JointChainNode* jointChainNode = &mNodes[v3];
        jointChainNode->mJointIndex = -1;
        jointChainNode->mTrans.x = 0.0f;
        jointChainNode->mTrans.y = 0.0f;
        jointChainNode->mTrans.z = 0.0f;
        jointChainNode->mVelocity.x = 0.0f;
        jointChainNode->mVelocity.y = 0.0f;
        jointChainNode->mVelocity.z = 0.0f;
        jointChainNode->mTargetTrans.x = 0.0f;
        jointChainNode->mTargetTrans.y = 0.0f;
        jointChainNode->mTargetTrans.z = 0.0f;
        jointChainNode->mMtx = NULL;
    }
    mVelocityScale = 1.0f / (mBrakeRate + mPullRate + 1.0f);
}

al::JointChain* al::createJointChain(al::LiveActor* actor, s32 jointNum, const char* tipJointName)
{
    al::LayoutAllocator allocator(sead::Heap::getCurrent());
    al::JointControllerCallback* callback = new al::JointControllerCallback((nw::os::IAllocator*)&allocator, al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel));
    al::JointChain* jointChain = new al::JointChain(actor->mModelKeeper, jointNum + 2);
    callback->mController = new al::JointChainDelegate(jointChain, &al::JointChain::calcJointMtx);
    al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel)->mPostCalculateCallbacks->pushBack(callback);

    jointChain->addJoint(actor->mModelKeeper->findJointIndex(tipJointName));
    s32 jointIndex = actor->mModelKeeper->findJointIndex(tipJointName);
    for (s32 i = 0; i < jointNum; i++) {
        jointIndex = actor->mModelKeeper->getParentJointIndex(jointIndex);
        jointChain->addJoint(jointIndex);
    }
    return jointChain;
}

sead::Matrix34f* al::ModelKeeper::getJointMtx(s32 jointIndex)
{
    return al::getJointWorldMtxPtr(mModelCtr->mGfxModel, jointIndex);
}

void rp::addBoomerang(sead::PtrArrayImpl* array, PunpunBoomerang* boomerang)
{
    s32 ptrNum = array->mPtrNum;
    if (ptrNum < array->mPtrNumMax) {
        array->mPtrs[ptrNum] = boomerang;
        array->mPtrNum++;
    }
}

PunpunBoomerang* Punpun::createBoomerang(const al::ActorInitInfo& info, const char* name, sead::PtrArrayImpl* boomerangs, f32 distance)
{
    PunpunBoomerang* p2;
    p2 = new PunpunBoomerang(this, name, distance);
    field<s32>(p2, 0x70) = (s32)boomerangs;
    vcall<void>(p2, 0x4, (s32)&info);
    return p2;
}

bool Punpun::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    PunpunStateBattle* stateBattle = mStateBattle;
    if (stateBattle->mIsDead) return false;
    return stateBattle->receiveMsg(msg, other, self);
}

void Punpun::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    PunpunStateBattle* stateBattle = mStateBattle;
    if (!stateBattle->mIsDead) {
        stateBattle->attackSensor(self, other);
        return;
    }
    al::sendMsg41(other, self);
}

void Punpun::startBattle()
{
    al::setNerve(this, &sPunpunNrvBattle);
}

void Punpun::appearForDemo()
{
    appear();
    al::setNerve(this, &sPunpunNrvDemo);
}

void Punpun::notifyPartnerDead()
{
    mStateBattle->enableAllPoints();
}

void Punpun::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Punpun", NULL);
    void* p = operator new(4);
    if (p) {
        void* p2 = p;
        p = p2;
        field<s32>(p2, 0x0) = (s32)al::getActorParamF32(this, "\203\165\201\133\203\201\203\211\203\223\224\362\213\227\227\243" /* ブーメラン飛距離 */);
    }
    mParam = (PunpunParam*)p;
    al::initNerve(this, &sPunpunNrvDemoAppear, 8);
    bool isGenerated = rp::isGeneratedByParent(info);
    mIsGenerated = isGenerated;
    if (!isGenerated) {
        mDefaultCamera = al::initObjectCamera(this, info, "Default");
        mShellAttackCamera = al::initObjectCamera(this, info, "ShellAttack");
    }
    mBoomerangs = createBoomerangs(info, field<f32>(bits(mParam->mBoomerangDistance), 0x0));
    void* p3 = operator new(32);
    void* p4 = p3;
    if (p4) {
        bool isVs2 = al::isObjectName(info, "PunpunVs2");
        sead::PtrArrayImpl* boomerangs = mBoomerangs;
        new (p4) PunpunStateDemoAppear(this, (al::ActorInitInfo*)&info, mDefaultCamera, boomerangs->mPtrNum != 0 ? (al::LiveActor*)*boomerangs->mPtrs : NULL, isVs2);
        p3 = p4;
    }
    al::initNerveState(this, (al::NerveStateBase*)p3, &sPunpunNrvDemoAppear, "[state]\223\157\217\352\203\146\203\202" /* [state]登場デモ */);
    mStateBattle = createStateBattle(info);
    const char* p5 = func_0032AEC8();
    al::initNerveState(this, mStateBattle, &sPunpunNrvBattle, p5);
    PunpunStateDown* stateDown = new PunpunStateDown(this, info);
    mStateDown = stateDown;
    al::initNerveState(this, (al::NerveStateBase*)stateDown, &sPunpunNrvBattleEnd, "[state]\203\137\203\105\203\223\203\146\203\202" /* [state]ダウンデモ */);
    al::JointChain* jointChain = al::createJointChain(this, 2, "Hair3");
    mHair = jointChain;
    jointChain->mPullRate = 0.8f;
    jointChain->mVelocityScale = 1.0f / (jointChain->mBrakeRate + jointChain->mPullRate + 1.0f);
    ItemStateScaleParam* scaleParam = new ItemStateScaleParam();
    mScaleParam = scaleParam;
    field<f32>(scaleParam, 0x10) = -0.25f;
    mScaleParam->mReactionSpring = 0.9f;
    mScaleParam->mReactionDamping = 0.7f;
    mScaleState = new ItemStateScale(mScaleParam);
    al::trySyncStageSwitchAppear(this);
}

void Punpun::kill()
{
    if (al::isOnSwitchDeadOn(&((al::IUseStageSwitch&)*this))) al::onSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    al::LiveActor::kill();
}

// Whether that was the last one.
bool Punpun::loseLife()
{
    s32 life = mLife - 1;
    mLife = life;
    return life <= 0 ? 1 : 0;
}

Punpun::Punpun(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mStateBattle = NULL;
    mStateDown = NULL;
    mHair = NULL;
    mDefaultCamera = NULL;
    mShellAttackCamera = NULL;
    mBoomerangs = NULL;
    mParam = NULL;
    mLife = 3;
    mIsGenerated = false;
    mCoinNum = 0;
    mScaleState = NULL;
    mScaleParam = NULL;
}

const char* func_0032AEC8()
{
    return (const char*)data_003C04BC;
}

void PunpunNrvDemoAppear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((Punpun*)a1->mHost, &sPunpunNrvBattle);
}
