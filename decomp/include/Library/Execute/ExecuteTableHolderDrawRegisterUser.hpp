#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_001E1E8C_38;
namespace al { class ExecuteOrder; }
namespace al { class ExecuteTableHolderDraw; }
namespace al { class ExecutorListActorModelDrawBase; }
namespace al { class ExecutorListBase; }
namespace al { class ExecutorListFunctor; }
namespace al { class ExecutorListIUseExecutorBase; }
namespace al { class ExecutorListIUseExecutorDraw; }
namespace al { class ExecutorListLayoutDrawBase; }
namespace al { class FunctorBase; }
namespace al { class LayoutActor; }
namespace al { class LayoutSystem; }
namespace al { class LiveActor; }
namespace nw { namespace gfx { class RenderContext; } }

// 0x50 bytes, as far as is known
class al::ExecuteTableHolderDraw
{
public:
    ExecuteTableHolderDraw(); // 001E2128
    ~ExecuteTableHolderDraw(); // 001E2180
    bool tryRegisterActor(al::LiveActor* actor, const char* listName); // 001E1EF8
    bool registerLayoutActor(al::LayoutActor* actor, const char* listName); // 001E1F64
    void init(const char* name, al::ExecuteOrder* orders, s32 orderNum); // 0024B160
    void createExecutorListTable(); // 001E203C
    bool tryRegisterFunctor(const al::FunctorBase& functor, const char* listName); // 001E1FD0
    void execute(); // 00335AAC
    void executeList(const char* listName); // 00335A48
    bool tryRegisterUser(void* user, const char* listName); // 001E1E8C

    const char* mName; // 0
    s32 mActiveListNum; // 4
    al::ExecutorListBase** mActiveLists; // 8
    s32 mListNum; // C
    s32 mMaxListNum; // 10
    al::ExecutorListBase** mLists; // 14
    s32 mMaxActorListNum; // 18
    s32 mActorListNum; // 1C
    al::ExecutorListActorModelDrawBase** mActorLists; // 20
    s32 mMaxLayoutListNum; // 24
    s32 mLayoutListNum; // 28
    al::ExecutorListLayoutDrawBase** mLayoutLists; // 2C
    s32 mMaxDrawListNum; // 30
    s32 mDrawListNum; // 34
    al::ExecutorListIUseExecutorDraw** mDrawLists; // 38
    s32 mMaxFunctorListNum; // 3C
    s32 mFunctorListNum; // 40
    al::ExecutorListFunctor** mFunctorLists; // 44
    nw::gfx::RenderContext* mRenderContext; // 48
    al::LayoutSystem* mLayoutSystem; // 4C
};

// 0x4 bytes, as far as is known
struct S_001E1E8C_38
{
    al::ExecutorListIUseExecutorBase* unk0; // 0
};
