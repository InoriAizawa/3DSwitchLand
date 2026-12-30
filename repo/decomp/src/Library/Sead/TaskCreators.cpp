#include "Library/Sead/TaskCreators.hpp"

#include "Library/Sead/AudioTask.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D6318[];

sead::TaskBase* sead::createAudioMgrTask(const sead::TaskConstructArg& arg)
{
    sead::HeapArray* heapArray = arg.mHeapArray;
    void* task = newFromHeap(0xC8, heapArray->mHeaps[heapArray->mPrimaryHeapIndex], 4);
    if (task) {
        new (task) sead::AudioTask((sead::TaskConstructArg*)&arg);
        field<s32>(task, 0x0) = (s32)data_003D6318;
        field<u8>(task, 0xC4) = 0;
    }
    return (sead::TaskBase*)task;
}

sead::TaskBase* sead::createControllerMgrTask(const sead::TaskConstructArg& arg)
{
    sead::HeapArray* heapArray = arg.mHeapArray;
    void* memory = newFromHeap(0xDC, heapArray->mHeaps[heapArray->mPrimaryHeapIndex], 4);
    if (!memory) return (sead::TaskBase*)memory;
    new (memory) sead::ControllerMgr((sead::TaskConstructArg*)&arg);
    return (sead::TaskBase*)memory;
}
