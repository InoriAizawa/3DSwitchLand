#include "Library/Execute/ExecutorListActorModelDraw.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::ExecutorListActorModelDraw::ExecutorListActorModelDraw(const char* name, s32 maxExecutorNum)
    : al::ExecutorListActorModelDrawBase(name, maxExecutorNum)
{

}

al::ExecutorListActorModelDraw::~ExecutorListActorModelDraw()
{

}

al::ExecutorActorModelDrawBase* al::ExecutorListActorModelDraw::createExecutor(const char* name)
{
    return (al::ExecutorActorModelDrawBase*)new al::ExecutorActorModelDraw(name);
}
