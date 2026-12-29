#include "Library/Clipping/ClippingFarClipFlag.hpp"

#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Types.hpp"

void al::ClippingActorHolder::setFarClipFlag(al::LiveActor* actor, u16 farClipFlag)
{
    al::ClippingActorInfo* info = mTargetList->tryFind(actor);
    if (!info) {
        info = mDeadList->tryFind(actor);
        if (!info) {
            info = mGroupTargetList->tryFind(actor);
            if (!info) info = mInvalidList->find(actor, NULL);
        }
    }
    info->mFarClipFlag = farClipFlag;
}
