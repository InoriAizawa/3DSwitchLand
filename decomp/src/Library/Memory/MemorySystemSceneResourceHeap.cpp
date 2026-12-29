#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::GfxMemoryMgr::createSceneHeap()
{
    sead::Heap* heap = create(0, "GfxFcramHeapScene", mAllHeap, 1, false);
    mSceneHeap = heap;
    mCurrentHeap = heap;
}

void al::MemorySystem::createSceneResourceHeap(const char* stageName)
{
    f32 sizeMegaBytes;
    const char* stage;
    s32 stageIter[2];
    s32 heapSize;
    if (stageName) {
        al::ByamlIter byamlIter(al::findOrCreateResource("ObjectData/GameSystemDataTable")->getByml("HeapSizeDefine"));
        s32 i = 0;
        if (byamlIter.getSize() > 0) {
            for (;;) {
                new (((al::ByamlIter*)stageIter)) al::ByamlIter();
                byamlIter.tryGetIterByIndex(((al::ByamlIter*)stageIter), i);
                stage = NULL;
                ((al::ByamlIter*)stageIter)->tryGetStringByKey(&stage, "Stage");
                if (al::isEqualString(stage, stageName)) break;
                i++;
                if (byamlIter.getSize() <= i) goto L3E;
            }
            sizeMegaBytes = 0.0f;
            ((al::ByamlIter*)stageIter)->tryGetFloatByKey(&sizeMegaBytes, "SceneResource");
            heapSize = toUInt(sizeMegaBytes * 1024.0f * 1024.0f);
            goto L3F;
        }
    }
L3E:;
    heapSize = 0x800000;
L3F:;
    al::createHeap(&mSceneResourceHeap, heapSize, "SceneHeapResource", NULL, true, 1);
}
