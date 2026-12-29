#pragma once

#include "Library/Execute/ExecutorListBase.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorActorModelDrawBase; }
namespace al { class ExecutorListActorModelDrawBase; }
namespace al { class LiveActor; }

// 0x1c bytes, as far as is known
class al::ExecutorListActorModelDrawBase : public al::ExecutorListBase
{
public:
    ExecutorListActorModelDrawBase(const char* name, s32 maxExecutorNum); // 001E7510
    ~ExecutorListActorModelDrawBase(); // 001E75B4
    virtual void executeList(); // 0033697C v08
    virtual bool isActive(); // 003369D4 v0C
    virtual al::ExecutorActorModelDrawBase* createExecutor(const char* name) { return NULL; } // pure in the game, v10
    void registerActor(al::LiveActor* actor); // 001E7408
    void createExecutorTable(s32 unused1, s32 unused2, s32 unused3); // 001E7320

    s32 mMaxExecutorNum; // 8
    s32 mExecutorNum; // C
    al::ExecutorActorModelDrawBase** mExecutors; // 10
    ActorLightType* mLightTypePtr; // 14
    s32 unk18; // 18
};

inline al::ExecutorListActorModelDrawBase::~ExecutorListActorModelDrawBase()
{
    for (s32 i = 0; mMaxExecutorNum > i; i++) {
        al::ExecutorActorModelDrawBase* executors = mExecutors[i];
        if (executors) delete executors;
    }
}
