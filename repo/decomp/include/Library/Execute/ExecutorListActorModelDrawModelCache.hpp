#pragma once

#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorActorModelDrawBase; }
namespace al { class ExecutorListActorModelDrawModelCache; }

// 0x1c bytes
class al::ExecutorListActorModelDrawModelCache : public al::ExecutorListActorModelDrawBase
{
public:
    ExecutorListActorModelDrawModelCache(const char* name, s32 maxExecutorNum); // 001E8AA0
    ~ExecutorListActorModelDrawModelCache(); // 001E8AB8
    virtual al::ExecutorActorModelDrawBase* createExecutor(const char* name); // 00336B88 v10

};
