#include "Library/Sead/HeapMgrDisposer.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sead/DateTimeUnixTime.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Types.hpp"

sead::HeapMgrDisposer::~HeapMgrDisposer()
{
    if (this == sHeapMgrDisposer) {
        sHeapMgrDisposer = NULL;
        sead::HeapMgr* heapMgr = sHeapMgr;
        heapMgr->vf00();
        sHeapMgr = NULL;
    }
}
