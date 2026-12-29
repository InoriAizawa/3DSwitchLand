#include "Library/Sead/ResourceMgrAdd.hpp"

#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::ResourceMgr::removeResource_(sead::Resource* resource)
{
    sead::ListNode* node = resource ? &resource->mListNode : NULL;
    if (field<s32>(node, 0xC) != 0) {
        field<s32>(node, 0xC) = 0;
        node->erase();
        mResources.mCount--;
    }
}

void sead::ResourceMgr::addResource_(sead::Resource* resource)
{
    sead::ListNode* node = resource ? &resource->mListNode : NULL;
    s32 oldList = field<s32>(node, 0xC);
    if (oldList != 0) {
        field<s32>(node, 0xC) = 0;
        node->erase();
        field<s32>(oldList, 0x8)--;
    }
    field<s32>(node, 0xC) = (s32)&mResources;
    mResources.mStartEnd.insertFront(node);
    mResources.mCount++;
}
