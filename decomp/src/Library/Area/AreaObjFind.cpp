#include "Library/Area/AreaObjFind.hpp"

#include "Item/Collider.hpp"
#include "Layout/ButtonTouchParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Controller/PadReplayInput.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::AreaObj* al::AreaObjDirector::findAreaObj(const char* name, const sead::Vector3f& position)
{
    s32 middle;
    s32 lower = 0;
    s32 upper = mGroupNum;
    if (upper > 0) {
        for (;;) {
            middle = (s32)(lower + upper + ((u32)(lower + upper) >> 0x1F)) >> 1;
            s32 order = strcmp(name, mGroups[middle]->mName);
            if (order > 0) {
                lower = middle + 1;
            } else {
                if (order >= 0) break;
                upper = middle;
                if (order == 0) break;
            }
            if (upper <= lower) return NULL;
        }
        al::AreaObjGroup* group = mGroups[middle];
        if (group) return group->findAreaObj(position);
    }
    return NULL;
}

al::AreaObj* al::AreaObjGroup::findAreaObj(const sead::Vector3f& position)
{
    al::AreaObj* areaObj = NULL;
    s32 index = (s32)areaObj;
    if (mAreaObjNum > 0) {
        do {
            al::AreaObj* candidate = mAreaObjs[index];
            if ((!areaObj || areaObj->mPriority <= candidate->mPriority) && candidate->isInVolume(position)) areaObj = candidate;
            index++;
        } while (mAreaObjNum > index);
    }
    return areaObj;
}

void al::Collider::clear()
{
    mHitInfoNum = 0;
    mFloorDepth = -99999.0f;
    mWallDepth = -99999.0f;
    mCeilingDepth = -99999.0f;
    mFixVector.x = 0.0f;
    mFixVector.y = 0.0f;
    mFixVector.z = 0.0f;
    mTimeInAir = -1;
    calcCheckPos(&mPreviousPosition);
    mPreviousRadius = mRadius;
}

bool al::isPadTriggerStart(s32 port)
{
    return al::isPadTrigger(port, 0x800);
}

bool al::isPadTrigger(s32 port, s32 mask)
{
    sead::ControllerBase* pad = al::getPadReplayInput(port);
    sead::ControllerBase* controllerBase2 = pad;
    s32 v2 = 0;
    if ((u32)(s32)controllerBase2 == (u32)v2) {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        controllerBase2 = (sead::ControllerBase*)sControllerMgr2->mControllers.mPtrNum;
        v2 = port;
        if ((u32)(s32)controllerBase2 > (u32)v2) {
            sead::Controller* controller = sControllerMgr2->mControllers.unsafeAt(port);
            controllerBase2 = (sead::ControllerBase*)controller;
            v2 = 0;
            if ((u32)(s32)controllerBase2 != (u32)v2) {
                pad = &controller->mBase;
                goto L11;
            }
        }
        pad = NULL;
    }
L11:;
    s32 isTrigger = pad->mPadTrig & mask;
    if (isTrigger != 0) isTrigger = 1;
    return isTrigger;
}

bool al::isNearAngleDegree(const sead::Vector3f& a, const sead::Vector3f& b, f32 degree)
{
    sead::Vector3f dirB;
    sead::Vector3f dirA;
    s32 isNear;
    f32 x = a.x;
    f32 y = a.y;
    f32 z = a.z;
    if (!(x * x + y * y + z * z < 1.0000001e-6f)) {
        f32 x2 = b.x;
        f32 y2 = b.y;
        f32 z2 = b.z;
        if (!(x2 * x2 + y2 * y2 + z2 * z2 < 1.0000001e-6f)) {
            dirA.x = x;
            dirA.y = a.y;
            dirA.z = a.z;
            dirA.normalize();
            dirB.x = b.x;
            dirB.y = b.y;
            dirB.z = b.z;
            dirB.normalize();
            f32 dot = dirA.x * dirB.x + dirA.y * dirB.y + dirA.z * dirB.z;
            if (dot >= cosF(degree * 0.017453292f)) {
                isNear = 1;
                return isNear;
            }
        }
    }
    isNear = 0;
    return isNear;
}

bool al::isVisAnimExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* visAnim = actor->mModelKeeper->mModelCtr->mVisAnim;
    if (!visAnim) return (s32)visAnim;
    return visAnim->isAnimExist(animName);
}

bool al::isMatAnimExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerMat* matAnim = actor->mModelKeeper->mModelCtr->mMatAnim;
    if (!matAnim) return (s32)matAnim;
    return matAnim->isAnimExist(animName);
}

bool al::isMtsAnimExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* mtsAnim = actor->mModelKeeper->mModelCtr->mMtsAnim;
    if (!mtsAnim) return (s32)mtsAnim;
    return mtsAnim->isAnimExist(animName);
}

bool al::isMtpAnimExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* mtpAnim = actor->mModelKeeper->mModelCtr->mMtpAnim;
    if (!mtpAnim) return (s32)mtpAnim;
    return mtpAnim->isAnimExist(animName);
}

bool al::isMclAnimExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* mclAnim = actor->mModelKeeper->mModelCtr->mMclAnim;
    if (!mclAnim) return (s32)mclAnim;
    return mclAnim->isAnimExist(animName);
}

bool al::isSklAnimExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSkl* sklAnim = actor->mModelKeeper->mModelCtr->mSklAnim;
    if (!sklAnim) return (s32)sklAnim;
    return sklAnim->isAnimExist(animName);
}

al::LayoutPaneGroup* al::LayoutKeeper::findPaneGroup(const char* groupName)
{
    nw::lyt::Group* group = mLayout->mGroupContainer->findGroupByName(groupName);
    void** paneGroup = mPaneGroups.mPtrs;
    void** paneGroupsEnd = &paneGroup[mPaneGroups.mPtrNum];
    while (paneGroup != paneGroupsEnd) {
        if ((u32)field<s32>(*paneGroup, 0x4) == (u32)(s32)group) return (al::LayoutPaneGroup*)*paneGroup;
        paneGroup = &paneGroup[1];
    }
    return NULL;
}
