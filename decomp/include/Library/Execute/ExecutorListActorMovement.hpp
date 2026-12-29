#pragma once

#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorActorExecuteBase; }
namespace al { class ExecutorListActorMovement; }

// 0x14 bytes
class al::ExecutorListActorMovement : public al::ExecutorListActorExecuteBase
{
public:
    ExecutorListActorMovement(const char* name, s32 maxExecutorNum); // 001E43CC
    virtual al::ExecutorActorExecuteBase* createExecutor(const char* name); // 003362B8 v10

};
