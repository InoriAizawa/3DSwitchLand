#include "Library/Clipping/ClippingGroupHolderRegister.hpp"

#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::ClippingGroupHolder::registerInfo(al::ClippingActorInfo* actorInfo, s32 groupId, s32 maxActorNum)
{
    al::ClippingGroup* group;
    s32 groupNum = mGroupNum;
    s32 i = 0;
    if (groupNum > 0) {
        al::ClippingGroup** groups = mGroups;
        while (groups[i]->mGroupId != groupId) {
            i++;
            if (groupNum <= i) goto L15;
        }
        group = groups[i];
        if (group) goto L3F;
    }
L15:;
    group = (al::ClippingGroup*)operator new(0x14);
    if (group) {
        group->mMaxInfoNum = maxActorNum;
        group->mInfoNum = 0;
        group->mGroupId = -1;
        group->mInfos = NULL;
        group->mIsClipped = false;
        void* infos = operator new[](maxActorNum << 2);
        group->mInfos = (al::ClippingActorInfo**)infos;
        s32 maxInfoNum = group->mMaxInfoNum;
        if (maxInfoNum > 0) {
            s32 clearedNum = maxInfoNum & 1;
            s32 isOddNum = clearedNum;
            if (isOddNum == 1) field<s32>(infos, 0x0) = 0;
            s32 maxInfoNum2 = group->mMaxInfoNum;
            s32 infoIndex = isOddNum == 1 ? 1 : 0;
            if (maxInfoNum2 > clearedNum) {
                do {
                    clearedNum += 2;
                    group->mInfos[infoIndex] = NULL;
                    group->mInfos[infoIndex + 1] = NULL;
                    infoIndex += 2;
                } while (group->mMaxInfoNum > clearedNum);
            }
        }
    }
    group->mGroupId = groupId;
    mGroups[mGroupNum] = group;
    mGroupNum++;
L3F:;
    group->mInfos[group->mInfoNum] = actorInfo;
    group->mInfoNum++;
}
