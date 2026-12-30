#include "Library/Nw/LinkListConstruct.hpp"

#include "Library/Nw/LinkListImpl.hpp"

// The constructors here are plain functions for arrays: the same code, once for every kind of list.
void nw::snd::internal::driver::constructEffectList(nw::ut::internal::LinkListImpl* list)
{
    list->mCount = 0;
    list->mNode.mNext = &list->mNode;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructPriorityList(nw::ut::internal::LinkListImpl* list)
{
    list->mCount = 0;
    list->mNode.mNext = &list->mNode;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructStreamPriorityList(nw::ut::internal::LinkListImpl* list)
{
    list->mCount = 0;
    list->mNode.mNext = &list->mNode;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructSequencePriorityList(nw::ut::internal::LinkListImpl* list)
{
    list->mCount = 0;
    list->mNode.mNext = &list->mNode;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::internal::constructTaskList(nw::ut::internal::LinkListImpl* list)
{
    list->mCount = 0;
    list->mNode.mNext = &list->mNode;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructWavePriorityList(nw::ut::internal::LinkListImpl* list)
{
    list->mCount = 0;
    list->mNode.mNext = &list->mNode;
    list->mNode.mPrev = &list->mNode;
}
