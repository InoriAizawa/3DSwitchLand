#pragma once

#include "Library/Sead/MethodType.hpp"
#include "Library/Sead/ResetEvent.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class CreateSystemTaskArg; }
namespace sead { class FrameBufferCtr; }
namespace sead { class Framework; }
namespace sead { class MethodTreeMgr; }
namespace sead { class TaskBase; }
namespace sead { class TaskCreateArg; }
namespace sead { class TaskMgr; }
namespace sead { class TaskMgrInitializeArg; }

// 0x14 bytes, as far as is known
class sead::TaskMgrInitializeArg
{
public:
    s32 mCreateQueueSize; // 0
    u32 mPrepareStackSize; // 4
    sead::TaskCreateArg* mRootTaskCreateArg; // 8
    sead::Heap* mHeap; // C
    sead::Framework* mParentFramework; // 10
};

// 0x28 bytes, as far as is known
class sead::Framework
{
public:
    Framework(); // 0010506C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void run(sead::Heap* heap, sead::TaskCreateArg* rootTaskCreateArg); // 002F33B4 v0C
    virtual void createSystemTasks(sead::TaskBase* rootTask, sead::CreateSystemTaskArg* arg); // 002F33B0 v10
    virtual sead::FrameBufferCtr* getMethodFrameBuffer(MethodType methodType) = 0; // v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual void initRun_(sead::Heap* heap); // 002F3484 v20
    virtual void runImpl_(); // 002F3488 v24
    virtual sead::MethodTreeMgr* createMethodTreeMgr_(sead::Heap* heap) = 0; // v28

    bool mReservesReset; // 4
    u8 unk5[0x3];
    void* mResetParameter; // 8
    sead::ResetEvent mResetEvent; // C
    sead::TaskMgr* mTaskMgr; // 1C
    sead::MethodTreeMgr* mMethodTreeMgr; // 20
    sead::Heap* mMethodTreeMgrHeap; // 24
};
