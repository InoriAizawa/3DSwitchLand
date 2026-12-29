#include "Library/Execute/ExecutorListActorMovementCalcAnim.hpp"

#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"
#include "Library/Execute/ExecutorActorMovementCalcAnim.hpp"
#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::ExecutorListActorMovementCalcAnim::ExecutorListActorMovementCalcAnim(const char* name, s32 maxExecutorNum)
    : al::ExecutorListActorExecuteBase(name, maxExecutorNum)
{

}

al::ExecutorActorExecuteBase* al::ExecutorListActorMovementCalcAnim::createExecutor(const char* name)
{
    return (al::ExecutorActorExecuteBase*)new al::ExecutorActorMovementCalcAnim(name);
}
