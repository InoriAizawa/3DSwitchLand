#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::AnimBinding::~AnimBinding()
{
    mAnimObjectsEnd = mAnimObjectsBegin;
    nw::os::IAllocator* animObjectAllocator = mAnimObjectAllocator;
    if (animObjectAllocator) {
        void** animObjectsBegin = mAnimObjectsBegin;
        if (animObjectsBegin) vcall<void>(animObjectAllocator, 0xC, (s32)animObjectsBegin);
    }
    mAnimGroupsEnd = mAnimGroupsBegin;
    nw::os::IAllocator* animGroupAllocator = mAnimGroupAllocator;
    if (animGroupAllocator) {
        nw::gfx::AnimGroup** animGroupsBegin = mAnimGroupsBegin;
        if (animGroupsBegin) vcall<void>(animGroupAllocator, 0xC, (s32)animGroupsBegin);
    }
}
