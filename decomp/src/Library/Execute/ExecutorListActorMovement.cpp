#include "Library/Execute/ExecutorListActorMovement.hpp"

#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"
#include "Library/Execute/ExecutorActorMovement.hpp"
#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::ExecutorListActorMovement::ExecutorListActorMovement(const char* name, s32 maxExecutorNum)
    : al::ExecutorListActorExecuteBase(name, maxExecutorNum)
{

}

al::ExecutorActorExecuteBase* al::ExecutorListActorMovement::createExecutor(const char* name)
{
    return (al::ExecutorActorExecuteBase*)new al::ExecutorActorMovement(name);
}
