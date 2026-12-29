#include "Library/Clipping/ViewGroupHolder.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ClippingFarClipFlag.hpp"
#include "Library/Clipping/ClippingGroupHolderRegister.hpp"
#include "Library/Clipping/ClippingJudgeIsOutOfFrustum.hpp"
#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Screen/TopScreenAspect.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

// Only the actors of the groups whose ViewCtrlArea the player is in are shown; those without a group always are.
void al::ViewGroupHolder::update()
{
    al::ViewGroup* group;
    if (unk10 == 0 && mViewCtrlAreaGroup) {
        s32 i = 1;
        if (mGroupNum > 1) {
            do {
                al::ViewGroup* groups = mGroups[i];
                i++;
                groups->mViewFlag = 0;
                groups->unk5 = 0;
            } while (mGroupNum > i);
        }
        s32 j = 0;
        for (;;) {
            al::AreaObjGroup* viewCtrlAreaGroup = mViewCtrlAreaGroup;
            if (viewCtrlAreaGroup->mAreaObjNum <= j) break;
            al::AreaObj* areaObj = viewCtrlAreaGroup->getAreaObj(j);
            if (rp::isPlayerInAreaObj(areaObj)) {
                s32 v2 = al::getAreaObjArg0(areaObj);
                s32 groupNum = mGroupNum;
                s32 viewId = v2;
                s32 k = 0;
                if (groupNum > 0) {
                    al::ViewGroup** groups2 = mGroups;
                    for (;;) {
                        group = groups2[k];
                        if (group->mViewId == viewId) break;
                        k++;
                        if (groupNum <= k) goto L2E;
                    }
                    if (group) group->mViewFlag = 1;
                }
            }
        L2E:;
            j++;
        }
    }
}

void al::ViewGroupHolder::endInit()
{
    mViewCtrlAreaGroup = al::getAreaObjGroup("ViewCtrlArea");
}

al::ViewGroupHolder::ViewGroupHolder()
{
    mViewCtrlAreaGroup = NULL;
    mDefaultGroup = NULL;
    mGroupNum = 0;
    mGroups = NULL;
    unk10 = 0;
    s32 v2 = 0;
    mGroups = (al::ViewGroup**)operator new[](0x200);
    s32 v3 = v2;
    do {
        v3 += 2;
        mGroups[v2] = NULL;
        mGroups[v2 + 1] = NULL;
        v2 += 2;
    } while (v3 < 128);
    void* defaultGroup = operator new(8);
    if (defaultGroup) {
        field<s32>(defaultGroup, 0x0) = -1;
        field<u8>(defaultGroup, 0x4) = 0;
        field<u8>(defaultGroup, 0x5) = 0;
    } else {
        defaultGroup = NULL;
    }
    mDefaultGroup = (al::ViewGroup*)defaultGroup;
    void* firstGroup = operator new(8);
    if (firstGroup) {
        field<s32>(firstGroup, 0x0) = -1;
        field<u8>(firstGroup, 0x4) = 0;
        field<u8>(firstGroup, 0x5) = 0;
    }
    *mGroups = (al::ViewGroup*)firstGroup;
    mGroupNum = 1;
    (*mGroups)->mViewId = 0;
    (*mGroups)->mViewFlag = 1;
}

void al::ClippingJudge::update()
{
    sead::Matrix34f* viewMtx = al::getSceneCameraViewMtxPtr();
    f32 fovyDegree = al::getSceneCameraFovyDegree();
    f32 aspect = al::getSceneCameraAspect();
    mFrustum->set(viewMtx, fovyDegree, aspect, 300.0f, 2000.0f);
    sead::StereoCamera* stereoCamera = al::getSceneStereoCamera();
    sead::Matrix44f* projectionMtx = stereoCamera->mLeftProjection.getProjectionMatrix();
    mFrustum->setStereo(&stereoCamera->mLeftCamera.mMatrix, projectionMtx);
}

al::ClippingJudge::ClippingJudge()
{
    mFrustum = NULL;
    mPlanes = NULL;
    unk8.x = 0.0f;
    unk8.y = 0.0f;
    unk8.z = 0.0f;
    unk14.x = 0.0f;
    unk14.y = 0.0f;
    unk14.z = 1.0f;
    mFrustum = new al::ViewFrustum();
    void* planes = operator new(0x60);
    if (planes) constructArray(planes, (void*)&construct<sead::Plane3f>, 16, 6);
    mPlanes = (sead::Plane3f*)planes;
}

sead::StereoCamera* al::getSceneStereoCamera()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
    return liveActorKit2->mSceneCameraInfo->mStereoCamera;
}

al::ClippingDirector::ClippingDirector(s32 maxActorNum)
{
    mJudge = NULL;
    mActorHolder = NULL;
    mGroupHolder = NULL;
    mViewGroupHolder = NULL;
    mJudge = new al::ClippingJudge();
    mActorHolder = new al::ClippingActorHolder(maxActorNum);
    mGroupHolder = new al::ClippingGroupHolder();
    mViewGroupHolder = new al::ViewGroupHolder();
    al::registerExecutorUser(this, "\203\116\203\212\203\142\203\163\203\223\203\117" /* クリッピング */);
}

void al::ClippingActorInfo::updateClipping(al::ClippingJudge* judge)
{
    u8* viewFlag = mViewFlag;
    bool v = judge->isClipped(*mTransPtr, viewFlag && *viewFlag == 1 ? 0 : (s16)mFarClipFlag, mRadius, mNearClipDistance);
    al::LiveActor* actor = mActor;
    if (!v) {
        if (actor->mFlags.mIsClipped) {
            al::LiveActor* actor2 = mActor;
            actor2->endClipped();
        }
    } else if (!actor->mFlags.mIsClipped) {
        al::LiveActor* actor3 = mActor;
        actor3->startClipped();
    }
}

bool rp::isPlayerInAreaObj(al::AreaObj* areaObj)
{
    return areaObj->isInVolume(rp::tryGetPlayerTrans((al::LiveActor*)areaObj));
}

void al::ClippingActorHolder::update(al::ClippingJudge* judge)
{
    s32 i = 0;
    for (;;) {
        al::ClippingActorInfoList* targetList = mTargetList;
        if (targetList->mInfoNum <= i) break;
        targetList->mInfos[i]->updateClipping(judge);
        i++;
    }
}

al::ClippingActorHolder::ClippingActorHolder(s32 maxActorNum)
{
    mActorNum = 0;
    mMaxActorNum = maxActorNum;
    mTargetList = NULL;
    mInvalidList = NULL;
    mDeadList = NULL;
    mGroupTargetList = NULL;
    mTargetList = new al::ClippingActorInfoList(mMaxActorNum);
    mInvalidList = new al::ClippingActorInfoList(mMaxActorNum);
    mDeadList = new al::ClippingActorInfoList(mMaxActorNum);
    mGroupTargetList = new al::ClippingActorInfoList(mMaxActorNum);
}

void al::ClippingDirector::execute()
{
    mJudge->update();
    mViewGroupHolder->update();
    mActorHolder->update(mJudge);
    mGroupHolder->update(mJudge);
}

void al::ClippingGroupHolder::update(al::ClippingJudge* judge)
{
    for (s32 i = 0; mGroupNum > i; i++) {
        s32 j = 0;
        al::ClippingGroup* groups = mGroups[i];
        if (groups->mInfoNum > 0) {
            while (groups->mInfos[j]->mActor->mFlags.mIsDead || (!groups->mInfos[j]->mActor->mFlags.mIsInvalidClipping && groups->mInfos[j]->judgeClipping(judge))) {
                j++;
                if (groups->mInfoNum <= j) goto L28;
            }
            if (!groups->mIsClipped) goto L69;
            groups->mIsClipped = false;
            s32 k = 0;
            if (groups->mInfoNum <= 0) goto L69;
            for (;;) {
                if (!groups->mInfos[k]->mActor->mFlags.mIsDead && groups->mInfos[k]->mActor->mFlags.mIsClipped) {
                    al::LiveActor* actor = groups->mInfos[k]->mActor;
                    actor->endClipped();
                }
                k++;
                if (groups->mInfoNum <= k) goto L69;
            }
        }
    L28:;
        if (!groups->mIsClipped) {
            groups->mIsClipped = true;
            for (s32 m = 0; groups->mInfoNum > m; m++) {
                if (!groups->mInfos[m]->mActor->mFlags.mIsDead && !groups->mInfos[m]->mActor->mFlags.mIsClipped) {
                    al::LiveActor* actor2 = groups->mInfos[m]->mActor;
                    actor2->startClipped();
                }
            }
        }
    L69:;
    }
}

al::ClippingGroupHolder::ClippingGroupHolder()
{
    mGroupNum = 0;
    mGroups = NULL;
    s32 v2 = 0;
    mGroups = (al::ClippingGroup**)operator new[](0x100);
    s32 v3 = v2;
    do {
        v3 += 2;
        mGroups[v2] = NULL;
        mGroups[v2 + 1] = NULL;
        v2 += 2;
    } while (v3 < 64);
}

al::ClippingActorInfoList::ClippingActorInfoList(s32 maxInfoNum)
{
    mMaxInfoNum = maxInfoNum;
    mInfoNum = 0;
    mInfos = NULL;
    void* p = operator new[](maxInfoNum << 2);
    mInfos = (al::ClippingActorInfo**)p;
    s32 maxInfoNum2 = mMaxInfoNum;
    if (maxInfoNum2 > 0) {
        s32 v2 = maxInfoNum2 & 1;
        s32 v3 = v2;
        if (v3 == 1) field<s32>(p, 0x0) = 0;
        s32 maxInfoNum3 = mMaxInfoNum;
        s32 v4 = v3 == 1 ? 1 : 0;
        if (maxInfoNum3 > v2) {
            do {
                v2 += 2;
                mInfos[v4] = NULL;
                mInfos[v4 + 1] = NULL;
                v4 += 2;
            } while (mMaxInfoNum > v2);
        }
    }
}

f32 al::getSceneCameraAspect()
{
    return al::getTopScreenAspect();
}

// A sphere in both eyes' view; no limit to the distance if farDistance is negative.
bool al::ViewFrustum::isInFrustumFar(const sead::Vector3f& position, f32 radius, f32 nearDistance, f32 farDistance)
{
    sead::Vector3f diff;
    diff.setSub(position, mPosition);
    f32 x5 = diff.x;
    f32 y = diff.y;
    f32 z = diff.z;
    f32 frontDistance = mFrontDir.x * x5 + mFrontDir.y * y + mFrontDir.z * z;
    if (!(nearDistance - radius > frontDistance) && (!(0.0f < farDistance) || !(farDistance + radius < frontDistance))) {
        f32 upDistance = mUpDir.x * x5 + mUpDir.y * y + mUpDir.z * z;
        f32 tanY = mTanY;
        f32 secantY = mSecantY;
        if (!(upDistance > 0.0f)) upDistance = -upDistance;
        if (!(upDistance > tanY * frontDistance + secantY * radius)) {
            f32 sideDistance = mSideDir.x * x5 + mSideDir.y * y + mSideDir.z * z;
            if (!al::isNearZero(mEyeOffset, 0.001f)) {
                f32 eyeOffset = mEyeOffset;
                f32 leftLimit = mEyeTanLeft * frontDistance + mEyeSecantLeft * radius;
                f32 x12 = sideDistance - eyeOffset;
                f32 rightLimit = mEyeTanRight * frontDistance + mEyeSecantRight * radius;
                f32 x14 = eyeOffset + sideDistance;
                if ((x12 > leftLimit && x14 > rightLimit) || (x12 < -rightLimit && x14 < -leftLimit)) return false;
            } else {
                f32 sideLimit = mTanX * frontDistance + mSecantX * radius;
                if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
                if (sideDistance > sideLimit) return false;
            }
            return true;
        }
    }
    return false;
}

bool al::ClippingActorInfo::judgeClipping(al::ClippingJudge* judge)
{
    u8* viewFlag = mViewFlag;
    return judge->isClipped(*mTransPtr, viewFlag && *viewFlag == 1 ? 0 : (s16)mFarClipFlag, mRadius, mNearClipDistance);
}

bool al::ClippingJudge::isClipped(const sead::Vector3f& position, s32 farClipFlag, f32 radius, f32 nearClipDistance)
{
    bool isInside;
    al::ViewFrustum* frustum = mFrustum;
    if (farClipFlag == 0) {
        isInside = frustum->isInFrustumFar(position, radius, nearClipDistance, -1.0f);
    } else {
        isInside = frustum->isInFrustum(position, radius, nearClipDistance);
    }
    return isInside ^ 1;
}
