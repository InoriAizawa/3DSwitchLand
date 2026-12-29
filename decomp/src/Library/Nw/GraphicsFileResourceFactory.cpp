#include "Library/Nw/GraphicsFileResourceFactory.hpp"

#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Sead/DirectResource.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

sead::DirectResource* nw::eft::GraphicsFileResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    void* resource = newFromHeap(0x34, heap, alignment);
    if (!resource) return (sead::DirectResource*)resource;
    new (resource) nw::eft::GraphicsFileResource();
    return (sead::DirectResource*)resource;
}

nw::eft::GraphicsFileResourceFactory::~GraphicsFileResourceFactory()
{

}
