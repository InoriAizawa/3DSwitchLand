#include "Library/Clipping/ClippingActorInfoList.hpp"

#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Clipping/ClippingFarClipFlag.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::ClippingActorInfo* al::ClippingActorInfoList::remove(al::LiveActor* actor)
{
    s32 foundIndex;
    al::ClippingActorInfo* info;
    s32 i = 0;
    foundIndex = i;
    s32 infoNum = mInfoNum;
    al::ClippingActorInfo** infos = mInfos;
    if (infoNum > 0) {
        while (infos[i]->mActor != actor) {
            i++;
            if (infoNum <= i) goto L14;
        }
        if (&foundIndex) foundIndex = i;
        info = mInfos[i];
        goto L15;
    }
L14:;
    info = *infos;
L15:;
    al::ClippingActorInfo** currentInfos = mInfos;
    currentInfos[foundIndex] = currentInfos[mInfoNum - 1];
    mInfoNum--;
    return info;
}

al::ClippingActorInfo* al::ClippingActorInfoList::find(al::LiveActor* actor, s32* index)
{
    s32 i = 0;
    s32 infoNum = mInfoNum;
    al::ClippingActorInfo** infos = mInfos;
    if (infoNum > 0) {
        while (infos[i]->mActor != actor) {
            i++;
            if (infoNum <= i) return *infos;
        }
        if (index) *index = i;
        return mInfos[i];
    }
    return *infos;
}

al::ClippingActorInfo* al::ClippingActorInfoList::tryFind(al::LiveActor* actor)
{
    s32 index = mInfoNum - 1;
    if (index > -1) {
        al::ClippingActorInfo** infos = mInfos;
        while (infos[index]->mActor != actor) {
            index--;
            if (index <= -1) return NULL;
        }
        return infos[index];
    }
    return NULL;
}

void al::ClippingActorHolder::validateClipping(al::LiveActor* actor)
{
    actor->mFlags.mIsInvalidClipping = false;
    al::ClippingActorInfo* info = mInvalidList->remove(actor);
    if (actor->mFlags.mIsDead) {
        mDeadList->add(info);
        return;
    }
    if (!info->isGroupClipping()) {
        mTargetList->add(info);
        return;
    }
    mGroupTargetList->add(info);
}

void al::ClippingActorInfoList::add(al::ClippingActorInfo* actorInfo)
{
    mInfos[mInfoNum] = actorInfo;
    mInfoNum++;
}

bool al::tryGetArg(f32* arg, const al::ActorInitInfo& info, s32 index)
{
    sead::FormatFixedSafeString<32> argName("Arg%d", index);
    return al::tryGetArgF32(arg, *info.mPlacementInfo, argName.cstr());
}
