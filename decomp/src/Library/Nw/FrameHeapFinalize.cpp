#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Sead/SoundHeap.hpp"

void nw::ut::FrameHeap::finalizeBase()
{
    nw::ut::internal::LinkListImpl* linkListImpl = &sHeaps;
    nw::ut::FrameHeap* frameHeap = nw::ut::FrameHeap::findContaining(linkListImpl, this);
    if (frameHeap) linkListImpl = &frameHeap->mChildren;
    linkListImpl->erase(&mLink);
    mMagic = 0;
}

nw::ut::internal::LinkListImpl::~LinkListImpl()
{
    eraseRange(mNode.mNext, &mNode);
}
