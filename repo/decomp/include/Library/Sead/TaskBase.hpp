#pragma once

#include "Library/Nn/Applet.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/FrameworkBase.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskState.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00223698_60;
struct S_00223698_60_1C;
struct S_00223698__1C;
struct S_00223B40_0;
struct S_002F1A70_1C_0;
namespace sead { class DelegateThread; }
namespace sead { class FaderTaskBase; }
namespace sead { class MethodTreeMgr; }
namespace sead { class TaskBase; }
namespace sead { class TaskCreateArg; }
namespace sead { class TaskCreateContextMgr; }
namespace sead { class TaskDelegateSlot; }
namespace sead { class TaskEvent; }
namespace sead { class TaskMgr; }
namespace sead { class TaskParameter; }

// 0x10 bytes, as far as is known
struct S_00223B40_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// What a task is to be made of: its class, its heaps, its parent and a parameter for it.
// 0x70 bytes, as far as is known
class sead::TaskCreateArg
{
public:
    TaskCreateArg(const sead::TaskClassID& classID); // 00292DC8
    TaskCreateArg(); // 002235E0
    void initializeForSystemTask(const sead::TaskClassID& classID); // 0024A5E0

    sead::TaskClassID mClassID; // 0
    sead::TaskHeapPolicy mHeapPolicies[4]; // 8
    s32 mPrimaryHeapIndex; // 48
    sead::TaskBase* mParent; // 4C
    sead::TaskParameter* mParameter; // 50
    sead::FaderTaskBase* mFader; // 54
    s32 unk58; // 58
    sead::TaskBase** mCreatedTask; // 5C
    void* mCreatedSlot; // 60
    s32 unk64; // 64
    u8 mTag; // 68
    u8 unk69[0x3];
    void* mCreatedCallback; // 6C
};

// Makes, prepares, runs and destroys the tasks; preparing happens on a thread of its own.
// 0x168 bytes, as far as is known
class sead::TaskMgr
{
public:
    TaskMgr(const sead::TaskMgrInitializeArg& arg); // 002F1EF4
    void tryDestroyTaskSync(sead::TaskBase* task); // 002F1A70
    bool changeTaskState_(sead::TaskBase* task, TaskState state); // 0021EA04
    sead::TaskBase* doCreateTask_(const sead::TaskCreateArg& arg, sead::HeapArray* heapArray); // 0021EBD4
    void createHeap_(sead::HeapArray* heapArray, const sead::TaskCreateArg& createArg); // 0021EC94
    sead::TaskBase* createTaskSync(const sead::TaskCreateArg& createArg); // 0024A328
    void calcCreation_(); // 002F1884
    void afterCalc(); // 002F1AB8
    void calcDestruction_(); // 002F1ABC
    static sead::TaskMgr* create(const sead::TaskMgrInitializeArg& arg); // 002F1854
    void appendToList_(sead::ListImpl* list, sead::TaskBase* task); // 0028CC10
    void createSystemObjects_(); // 002F1BD8
    void prepare_(); // 002F1DC0
    void destroyTaskSync(sead::TaskBase* task); // 00223880
    bool requestCreateTask(const sead::TaskCreateArg& arg, sead::TaskDelegateSlot* a2); // 00223698
    bool isDestroyable_(sead::TaskBase* task); // 0021ED88

    sead::CriticalSection mCriticalSection; // 0
    sead::Framework* mParentFramework; // 1C
    sead::DelegateThread* mPrepareThread; // 20
    sead::TaskBase* mNullFaderTask; // 24
    sead::ListImpl mPrepareList; // 28
    sead::ListImpl mUnusedList0; // 34
    sead::ListImpl mActiveList; // 40
    sead::ListImpl mUnusedList1; // 4C
    sead::ListImpl mUnusedList2; // 58
    sead::ListImpl mDestroyableList; // 64
    sead::HeapArray mHeapArray; // 70
    sead::TaskCreateContextMgr* mCreateContextMgr; // 88
    s32 mMaxCreateQueueSize; // 8C
    sead::TaskBase* mRootTask; // 90
    sead::TaskCreateArg mRootTaskCreateArg; // 94
    sead::TaskMgrInitializeArg mInitializeArg; // 104
    sead::MethodTreeNode mMethodTreeNode; // 118
};

// 0x14 bytes, as far as is known
struct S_002F1A70_1C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x3c bytes, as far as is known
struct S_00223698_60
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_00223698_60_1C* unk1C; // 1C
    u8 unk20[0x18];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0xc bytes, as far as is known
struct S_00223698__1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00223698_60_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x6c bytes, as far as is known
class sead::TaskBase : public sead::IDisposer
{
public:
    TaskBase(const sead::TaskConstructArg& arg, const char* name); // 0028B894
    ~TaskBase(); // 00223988
    SEAD_RTTI_BASE(sead::TaskBase);
    virtual void pauseCalc(bool isPaused) {} // v0C
    virtual void pauseDraw(bool isPaused) {} // v10
    virtual void pauseCalcRec(bool isPaused) {} // v14
    virtual void pauseDrawRec(bool isPaused) {} // v18
    virtual void pauseCalcChild(bool isPaused) {} // never called: not in the game, v1C
    virtual void pauseDrawChild(bool isPaused) {} // never called: not in the game, v20
    virtual void prepare(); // 002F2A68 v24
    virtual void enterCommon(); // 002F29CC v28
    virtual void enter(); // 002F2A60 v2C
    virtual void exit(); // 002F2A5C v30
    virtual void onEvent(const sead::TaskEvent& event); // 002F2A64 v34
    virtual void attachCalcImpl() {} // v38
    virtual void attachDrawImpl() {} // v3C
    virtual void detachCalcImpl() {} // v40
    virtual void detachDrawImpl() {} // v44
    virtual s32 vf48() { return 0; } // v48
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType) { return NULL; } // v4C
    void attachMethod_(s32 methodType, sead::MethodTreeNode* node); // 00223A88
    sead::MethodTreeMgr* getMethodTreeMgr_(); // 00223B40
    void attachCalcAndDraw(); // 002F2A30
    void adjustHeap(s32 index, u32 margin); // 0021E964

    sead::TreeNode mTreeNode; // 10
    sead::TaskBase* mTreeData; // 20
    sead::SafeString mName; // 24
    sead::TaskParameter* mParameter; // 2C
    s32 mFlags; // 30
    sead::ListNode mListNode; // 34
    sead::TaskBase* mListData; // 3C
    sead::ListImpl* mList; // 40
    sead::HeapArray mHeapArray; // 44
    sead::TaskMgr* mTaskMgr; // 5C
    TaskState mState; // 60
    u8 mTag; // 61
    u8 unk62[0x2];
    sead::TaskClassID mClassID; // 64
};
