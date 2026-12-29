#pragma once

#include "Library/Sead/ResourceMgr.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class Resource; }
namespace sead { class ResourceMgr; }

// The virtual functions of sead::Resource.
// 0x20 bytes, as far as is known
class sead::Resource : public sead::IDisposer
{
public:
    ~Resource(); // 002F2994
    SEAD_RTTI_BASE(sead::Resource);
    virtual void doPostCreate_(); // 002F2990 v0C

    sead::ListNode mListNode; // 10
    sead::Resource* mListData; // 18
    sead::ListImpl* mList; // 1C
};

extern sead::ResourceMgr* sResourceMgr;
inline sead::Resource::~Resource()
{
    sead::ResourceMgr* resourceMgr = sResourceMgr;
    if (resourceMgr) resourceMgr->removeResource_(this);
}
