#include "MapObj/BlockRailHolder.hpp"

#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ClippingFarClipFlag.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/ActorFactoryCreateLong.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void rp::tryConnectBlockRail(BlockRail* rail1, BlockRail* rail2)
{
    sead::Vector3f end2;
    sead::Vector3f start1;
    sead::Vector3f end1;
    sead::Vector3f start2;
    rail1->calcPos(&start1, 0.0f);
    rail1->calcPos(&end1, 1.0f);
    rail2->calcPos(&start2, 0.0f);
    rail2->calcPos(&end2, 1.0f);
    f32 x17 = start1.x - start2.x;
    f32 x18 = start1.y - start2.y;
    f32 x19 = start1.z - start2.z;
    if (__builtin_sqrtf(x17 * x17 + x18 * x18 + x19 * x19) < 10.0f) {
        if (!rail1->isTerminater() && !rail1->mStartRail) rail1->mStartRail = rail2;
        if (!rail2->isTerminater() && !rail2->mStartRail) rail2->mStartRail = rail1;
    }
    if (!rail2->isTerminater()) {
        f32 x32 = start1.x - end2.x;
        f32 x33 = start1.y - end2.y;
        f32 x34 = start1.z - end2.z;
        if (__builtin_sqrtf(x32 * x32 + x33 * x33 + x34 * x34) < 10.0f) {
            if (!rail1->isTerminater() && !rail1->mStartRail) rail1->mStartRail = rail2;
            if (!rail2->isTerminater() && !rail2->mEndRail) rail2->mEndRail = rail1;
        }
    }
    if (!rail1->isTerminater()) {
        f32 x47 = end1.x - start2.x;
        f32 x48 = end1.y - start2.y;
        f32 x49 = end1.z - start2.z;
        if (__builtin_sqrtf(x47 * x47 + x48 * x48 + x49 * x49) < 10.0f) {
            if (!rail1->isTerminater() && !rail1->mEndRail) rail1->mEndRail = rail2;
            if (!rail2->isTerminater() && !rail2->mStartRail) rail2->mStartRail = rail1;
        }
        if (!rail2->isTerminater()) {
            f32 x62 = end1.x - end2.x;
            f32 x63 = end1.y - end2.y;
            f32 x64 = end1.z - end2.z;
            if (__builtin_sqrtf(x62 * x62 + x63 * x63 + x64 * x64) < 10.0f) {
                if (!rail1->isTerminater() && !rail1->mEndRail) rail1->mEndRail = rail2;
                if (!rail2->isTerminater() && !rail2->mEndRail) rail2->mEndRail = rail1;
            }
        }
    }
}

void rp::createBlockRailTerminater(BlockRail* rail, const al::ActorInitInfo& info, const sead::Vector3f& trans, const sead::Vector3f& front)
{
    sead::Matrix34f matrix;
    sead::Vector3f upDir;
    al::LiveActor* terminater;
    if (rail->mEndModelName) {
        al::ActorInitInfo actorInitInfo;
        actorInitInfo.initViewIdHostActor(info, rail);
        terminater = new al::LiveActor("\203\165\203\215\203\142\203\116\203\214\201\133\203\213\213\363\217\111\222\133" /* ブロックレール空終端 */);
        al::initActorWithArchiveName(terminater, actorInitInfo, rail->mEndModelName, NULL);
        al::calcUpDir(&upDir, rail);
        al::makeMtxUpSidePos(&matrix, upDir, front, trans);
        al::updatePoseMtx(terminater, &matrix);
        if (al::tryStartMclAnimIfExist(terminater, "RailColor")) al::setMclAnimFrameAndStop(terminater, (f32)rail->mRailColor);
        vcall<void>(terminater, 0xC);
    }
}

void rp::createBlockRailTerminaters(BlockRail* rail, const al::ActorInitInfo& info)
{
    sead::Vector3f vector2;
    sead::Vector3f dir;
    sead::Vector3f vector;
    if (!rail->isTerminater()) {
        if (!rail->mStartRail) {
            rail->calcPos(&vector, 0.0f);
            rail->calcDir(&dir, 0.0f);
            f32 x13 = -dir.y;
            f32 x14 = -dir.z;
            vector2.x = -dir.x;
            vector2.y = x13;
            vector2.z = x14;
            rp::createBlockRailTerminater(rail, info, vector, vector2);
        }
        if (!rail->mEndRail) {
            rail->calcPos(&vector2, 1.0f);
            rail->calcDir(&dir, 1.0f);
            rp::createBlockRailTerminater(rail, info, vector2, dir);
        }
    }
}

void BlockRailHolder::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    s32 railNum;
    s32 i = 0;
    if (mRailNum - 1 > 0) {
        do {
            railNum = mRailNum;
            s32 v = i + 1;
            while (railNum > v) {
                BlockRail** rails = mRails;
                rp::tryConnectBlockRail(rails[i], rails[v]);
                railNum = mRailNum;
                v++;
            }
            i++;
        } while (railNum - 1 > i);
    }
    for (s32 j = 0; mRailNum > j; j++) {
        rp::createBlockRailTerminaters(mRails[j], info);
    }
}

BlockRailHolder::BlockRailHolder()
{
    mRails = NULL;
    mMaxRailNum = 0x60;
    mRailNum = 0;
    void* buffer = operator new[](0x180);
    mRails = (BlockRail**)buffer;
    s32 maxRailNum = mMaxRailNum;
    if (maxRailNum > 0) {
        s32 v2 = maxRailNum & 1;
        s32 v3 = v2;
        if (v3 == 1) field<s32>(buffer, 0x0) = 0;
        s32 maxRailNum2 = mMaxRailNum;
        s32 v4 = v3 == 1 ? 1 : 0;
        if (maxRailNum2 > v2) {
            do {
                v2 += 2;
                mRails[v4] = NULL;
                mRails[v4 + 1] = NULL;
                v4 += 2;
            } while (mMaxRailNum > v2);
        }
    }
}

void al::ActorInitInfo::initViewIdHostActor(const al::ActorInitInfo& info, al::LiveActor* actor)
{
    mPlacementInfo = info.mPlacementInfo;
    mLayoutInitInfo = info.mLayoutInitInfo;
    mExecuteDirector = info.mExecuteDirector;
    mEffectSystem = info.mEffectSystem;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::ClippingActorInfo* clippingActorInfo = liveActorKit->mClippingDirector->mActorHolder->findInfo(actor);
    mClippingViewId = clippingActorInfo->mViewId;
}

al::ClippingActorInfo* al::ClippingActorHolder::findInfo(al::LiveActor* actor)
{
    al::ClippingActorInfo* clippingActorInfo = mTargetList->tryFind(actor);
    if (!clippingActorInfo) {
        clippingActorInfo = mDeadList->tryFind(actor);
        if (!clippingActorInfo) {
            clippingActorInfo = mGroupTargetList->tryFind(actor);
            if (!clippingActorInfo) return mInvalidList->find(actor, NULL);
        }
    }
    return clippingActorInfo;
}
