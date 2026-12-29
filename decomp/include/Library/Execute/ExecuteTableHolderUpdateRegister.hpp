#pragma once

#include "Types.hpp"

struct S_001E360C_34;
struct S_001E3678_40;
namespace al { class ExecuteOrder; }
namespace al { class ExecuteTableHolderUpdate; }
namespace al { class ExecutorListActorExecuteBase; }
namespace al { class ExecutorListBase; }
namespace al { class ExecutorListFunctor; }
namespace al { class ExecutorListIUseExecutorBase; }
namespace al { class ExecutorListIUseExecutorUpdate; }
namespace al { class ExecutorListLayoutUpdate; }
namespace al { class FunctorBase; }
namespace al { class LayoutActor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_001E360C_34
{
    al::ExecutorListIUseExecutorBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E3678_40
{
    al::ExecutorListFunctor* unk0; // 0
};

// 0x44 bytes, as far as is known
class al::ExecuteTableHolderUpdate
{
public:
    ExecuteTableHolderUpdate(); // 001E3B5C
    void registerActor(al::LiveActor* actor, const char* listName); // 001E354C
    void registerLayoutActor(al::LayoutActor* actor, const char* listName); // 001E35AC
    void init(al::ExecuteOrder* orders, s32 orderNum); // 001E37D0
    void createExecutorListTable(); // 001E36E4
    void execute(); // 00336154
    void executeList(const char* listName); // 003360F0
    bool tryRegisterFunctor(const al::FunctorBase& functor, const char* listName); // 001E3678
    bool tryRegisterUser(void* user, const char* listName); // 001E360C

    s32 mActiveListNum; // 0
    al::ExecutorListBase** mActiveLists; // 4
    s32 mListNum; // 8
    s32 mMaxListNum; // C
    al::ExecutorListBase** mLists; // 10
    s32 mMaxActorListNum; // 14
    s32 mActorListNum; // 18
    al::ExecutorListActorExecuteBase** mActorLists; // 1C
    s32 mMaxLayoutListNum; // 20
    s32 mLayoutListNum; // 24
    al::ExecutorListLayoutUpdate** mLayoutLists; // 28
    s32 mMaxExecuteListNum; // 2C
    s32 mExecuteListNum; // 30
    al::ExecutorListIUseExecutorUpdate** mExecuteLists; // 34
    s32 mMaxFunctorListNum; // 38
    s32 mFunctorListNum; // 3C
    al::ExecutorListFunctor** mFunctorLists; // 40
};
