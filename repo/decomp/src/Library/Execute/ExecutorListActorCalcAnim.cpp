#include "Library/Execute/ExecutorListActorCalcAnim.hpp"

#include "Library/Execute/ExecutorActorCalcAnim.hpp"
#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"
#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::ExecutorListActorCalcAnim::ExecutorListActorCalcAnim(const char* name, s32 maxExecutorNum)
    : al::ExecutorListActorExecuteBase(name, maxExecutorNum)
{

}

al::ExecutorActorExecuteBase* al::ExecutorListActorCalcAnim::createExecutor(const char* name)
{
    return (al::ExecutorActorExecuteBase*)new al::ExecutorActorCalcAnim(name);
}
