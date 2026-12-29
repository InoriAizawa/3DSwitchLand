#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void al::MemorySystem::createCourseSelectHeap()
{
    al::createHeap(&mCourseSelectResourceHeap, 0x480000, "CourseSelectHeapResource", NULL, true, -1);
    mGfxMemoryMgr->saveVramPosition((al::GfxVramPosition*)field<s32>(this, 0x28));
    mGfxMemoryMgr->createSceneHeap();
    al::createHeap(&mCourseSelectHeap, 0x800000, "CourseSelectHeap", NULL, false, -1);
}
