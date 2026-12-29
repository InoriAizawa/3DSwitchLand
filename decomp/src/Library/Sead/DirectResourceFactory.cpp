#include "Library/Sead/DirectResourceFactory.hpp"

#include "Library/Sead/DirectResource.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

sead::DirectResource* sead::DirectResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    void* resource = newFromHeap(0x30, heap, alignment);
    if (!resource) return (sead::DirectResource*)resource;
    new (resource) sead::DirectResource();
    return (sead::DirectResource*)resource;
}

sead::DirectResourceFactory::~DirectResourceFactory()
{

}
