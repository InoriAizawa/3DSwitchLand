#pragma once

#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorActorModelDrawBase; }
namespace al { class ExecutorListActorModelDraw; }

// 0x1c bytes
class al::ExecutorListActorModelDraw : public al::ExecutorListActorModelDrawBase
{
public:
    ExecutorListActorModelDraw(const char* name, s32 maxExecutorNum); // 001E7DF8
    ~ExecutorListActorModelDraw(); // 001E7E10
    virtual al::ExecutorActorModelDrawBase* createExecutor(const char* name); // 00336B10 v10

};
