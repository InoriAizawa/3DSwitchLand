#include "Library/Sead/NarcArchiveResFactory.hpp"

#include "Library/Sead/DirectResource.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

sead::NarcArchiveResFactory::~NarcArchiveResFactory()
{

}

sead::DirectResource* sead::NarcArchiveResFactory::newResource(sead::Heap* heap, s32 alignment)
{
    void* memory = newFromHeap(0x64, heap, alignment);
    if (!memory) return (sead::DirectResource*)memory;
    new (memory) sead::NarcArchiveRes();
    return (sead::DirectResource*)memory;
}
