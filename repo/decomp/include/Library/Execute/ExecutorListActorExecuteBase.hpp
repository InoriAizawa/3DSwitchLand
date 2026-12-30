#pragma once

#include "Library/Execute/ExecutorListBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorActorExecuteBase; }
namespace al { class ExecutorListActorExecuteBase; }
namespace al { class LiveActor; }

// 0x14 bytes, as far as is known
class al::ExecutorListActorExecuteBase : public al::ExecutorListBase
{
public:
    ExecutorListActorExecuteBase(const char* name, s32 maxExecutorNum); // 002415D4
    virtual void executeList(); // 00336684 v08
    virtual bool isActive(); // 003366C4 v0C
    virtual al::ExecutorActorExecuteBase* createExecutor(const char* name) = 0; // v10
    void registerActor(al::LiveActor* actor); // 001E5A98
    void createExecutorTable(); // 001E5A60

    s32 mMaxExecutorNum; // 8
    s32 mExecutorNum; // C
    al::ExecutorActorExecuteBase** mExecutors; // 10
};
