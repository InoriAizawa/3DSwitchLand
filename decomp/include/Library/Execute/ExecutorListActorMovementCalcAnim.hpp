#pragma once

#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorActorExecuteBase; }
namespace al { class ExecutorListActorMovementCalcAnim; }

// 0x14 bytes
class al::ExecutorListActorMovementCalcAnim : public al::ExecutorListActorExecuteBase
{
public:
    ExecutorListActorMovementCalcAnim(const char* name, s32 maxExecutorNum); // 001E859C
    virtual al::ExecutorActorExecuteBase* createExecutor(const char* name); // 00336B3C v10

};
