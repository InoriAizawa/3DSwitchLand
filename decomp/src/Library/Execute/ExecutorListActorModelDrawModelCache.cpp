#include "Library/Execute/ExecutorListActorModelDrawModelCache.hpp"

#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::ExecutorListActorModelDrawModelCache::ExecutorListActorModelDrawModelCache(const char* name, s32 maxExecutorNum)
    : al::ExecutorListActorModelDrawBase(name, maxExecutorNum)
{

}

al::ExecutorListActorModelDrawModelCache::~ExecutorListActorModelDrawModelCache()
{

}

al::ExecutorActorModelDrawBase* al::ExecutorListActorModelDrawModelCache::createExecutor(const char* name)
{
    return (al::ExecutorActorModelDrawBase*)new al::ExecutorActorModelDrawModelCache(name);
}
