#include "Library/Sead/ResourceMgrPostCreate.hpp"

#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/ResourcePostCreate.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::ResourceMgr::postCreate()
{
    sead::ListNode* next = mPostCreateResources.mStartEnd.mNext;
    while ((s32)next != (s32)&mPostCreateResources) {
        sead::postCreateResource((sead::Resource*)field<s32>(next, 0x8));
        next = mPostCreateResources.mStartEnd.mNext;
    }
}
