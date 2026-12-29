#pragma once

#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorActorExecuteBase; }
namespace al { class ExecutorListActorCalcAnim; }

// 0x14 bytes
class al::ExecutorListActorCalcAnim : public al::ExecutorListActorExecuteBase
{
public:
    ExecutorListActorCalcAnim(const char* name, s32 maxExecutorNum); // 001E43B4
    virtual al::ExecutorActorExecuteBase* createExecutor(const char* name); // 00336290 v10

};
