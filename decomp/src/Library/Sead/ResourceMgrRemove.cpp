#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::ResourceMgr::removePostCreateResource_(sead::Resource* resource)
{
    sead::ListNode* listNode = resource ? &resource->mListNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mPostCreateResources.mCount--;
    }
}
