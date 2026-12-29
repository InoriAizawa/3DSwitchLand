#include "Library/Sead/TaskBase.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/CtrController.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/MethodTreeMgr.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskDelegateSlot.hpp"
#include "Library/Sead/TaskEvent.hpp"
#include "Library/Sead/TaskParameter.hpp"
#include "Library/Sead/TaskState.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003A27B4[];

sead::TaskCreateArg::TaskCreateArg()
{
    mClassID.mType = 0;
    mClassID.mFactory = NULL;
    mPrimaryHeapIndex = 0;
    mParent = NULL;
    mParameter = NULL;
    mFader = NULL;
    unk58 = 0;
    mCreatedTask = NULL;
    mCreatedSlot = NULL;
    unk64 = -1;
    mTag = 1;
    mCreatedCallback = NULL;
}

bool sead::CriticalSection::tryLock()
{
    if (tls() != mLock.mOwner) {
        for (;;) {
            s32 v = ldrex((s32)&mLock);
            if (v <= 0) break;
            s32 v2 = strex(-v, (s32)&mLock);
            if (v2 == 0) {
                mLock.mOwner = tls();
                goto LE;
            }
        }
        clrex();
        return false;
    }
LE:;
    mLock.mLockCount++;
    return true;
}

bool sead::TaskMgr::requestCreateTask(const sead::TaskCreateArg& arg, sead::TaskDelegateSlot* a2)
{
    s32 v4;
    ((sead::CriticalSection*)this)->lock();
    sead::TaskCreateContextMgr* createContextMgr = mCreateContextMgr;
    if (createContextMgr->mContextList.mCount < createContextMgr->mMaxContextNum) {
        void* freeContexts = createContextMgr->mFreeContexts;
        if (freeContexts) {
            createContextMgr->mFreeContexts = (void*)field<s32>(freeContexts, 0x0);
            field<s32>(freeContexts, 0x0) = 0;
            new ((u8*)freeContexts + 0x4) sead::TaskCreateArg();
            v4 = (s32)freeContexts;
            field<s32>(freeContexts, 0x74) = (s32)data_003D9888;
            field<s32>(freeContexts, 0x7C) = (s32)((u8*)freeContexts + 0x78);
            field<s32>(freeContexts, 0x80) = 0;
            field<s32>(freeContexts, 0x78) = (s32)((u8*)freeContexts + 0x78);
            field<s32>(v4, 0x84) = 0;
            field<s32>(v4, 0x88) = 0;
        } else {
            v4 = 0;
        }
        createContextMgr->mContextList.mStartEnd.insertFront((sead::ListNode*)(v4 + 0x84));
        createContextMgr->mContextList.mCount++;
        if (v4 != 0) {
            memcpy((void*)(v4 + 4), &arg, 0x70);
            void* createdSlot = arg.mCreatedSlot;
            if (a2) {
                s32 v8 = v4 + 0x74;
                if (a2->mIsConnected) {
                    sead::ListImpl* list = a2->mList;
                    if (list) {
                        a2->mList = NULL;
                        a2->mListNode.erase();
                        list->mCount--;
                    }
                    a2->mIsConnected = false;
                }
                sead::ListImpl* list2 = a2->mList;
                if (list2) {
                    a2->mList = NULL;
                    a2->mListNode.erase();
                    list2->mCount--;
                }
                a2->mList = (sead::ListImpl*)(v8 + 4);
                ((sead::ListNode*)(v8 + 4))->insertFront(&a2->mListNode);
                field<s32>(v8, 0xC)++;
                a2->mIsConnected = true;
            }
            if (createdSlot) {
                s32 v11 = v4 + 0x74;
                if (field<u8>(createdSlot, 0x38) != 0) {
                    s32 v12 = field<s32>(createdSlot, 0x1C);
                    if (v12 != 0) {
                        field<s32>(createdSlot, 0x1C) = 0;
                        ((sead::ListNode*)((u8*)createdSlot + 0x10))->erase();
                        field<s32>(v12, 0x8)--;
                    }
                    field<u8>(createdSlot, 0x38) = 0;
                }
                s32 v14 = field<s32>(createdSlot, 0x1C);
                if (v14 != 0) {
                    field<s32>(createdSlot, 0x1C) = 0;
                    ((sead::ListNode*)((u8*)createdSlot + 0x10))->erase();
                    field<s32>(v14, 0x8)--;
                }
                field<s32>(createdSlot, 0x1C) = v11 + 4;
                ((sead::ListNode*)(v11 + 4))->insertFront((sead::ListNode*)((u8*)createdSlot + 0x10));
                field<s32>(v11, 0xC)++;
                field<u8>(createdSlot, 0x38) = 1;
            }
            ((sead::CriticalSection*)this)->unlock();
            return true;
        }
    }
    ((sead::CriticalSection*)this)->unlock();
    return false;
}

void sead::TaskMgr::destroyTaskSync(sead::TaskBase* task)
{
    s32 b30[7];
    ((sead::CriticalSection*)this)->lock();
    for (;;) {
        sead::TreeNode* child = task->mTreeNode.mChild;
        if (!child) break;
        destroyTaskSync((sead::TaskBase*)field<s32>(child, 0x10));
    }
    if (changeTaskState_(task, cTaskState_Dead)) {
        task->mTreeNode.detachAll();
        sead::Heap* heaps = task->mHeapArray.mHeaps[0];
        sead::Heap* heaps2 = task->mHeapArray.mHeaps[1];
        sead::Heap* heaps3 = task->mHeapArray.mHeaps[2];
        sead::Heap* heaps4 = task->mHeapArray.mHeaps[3];
        s32 v6 = field<s32>(task, 0x54);
        b30[5] = task->mHeapArray.mPrimaryHeapIndex;
        s32 i = 0;
        b30[0] = (s32)heaps;
        b30[1] = (s32)heaps2;
        b30[2] = (s32)heaps3;
        b30[3] = (s32)heaps4;
        b30[4] = v6;
        s32 sRootHeapNum2 = sRootHeapNum;
        if (sRootHeapNum2 > 0) {
            do {
                s32 v7 = b30[i];
                if (v7 != 0) vcall<void>(v7, 0xC);
                i++;
            } while (i < sRootHeapNum2);
        }
    }
    ((sead::CriticalSection*)this)->unlock();
}

sead::ControlDevice* sead::ControllerMgr::getControlDevice(s32 id)
{
    s32 v;
    sead::ListNode* next = mDeviceList.mNext;
    s32 deviceListOffset = mDeviceListOffset;
    for (;;) {
        v = (s32)((u8*)next + -deviceListOffset);
        if (v == (s32)((u8*)this + -mDeviceListOffset + 0xC0)) break;
        if (field<u8>(v, 0xC) != id) {
            next = (sead::ListNode*)field<s32>(v, deviceListOffset + 0x4);
            continue;
        }
        return (sead::ControlDevice*)v;
    }
    v = 0;
    return (sead::ControlDevice*)v;
}

sead::TaskBase::~TaskBase()
{
    sead::TaskMgr* taskMgr = mTaskMgr;
    if (taskMgr) {
        for (;;) {
            sead::TreeNode* child = mTreeNode.mChild;
            if (!child) break;
            mTaskMgr->tryDestroyTaskSync((sead::TaskBase*)field<s32>(child, 0x10));
        }
    }
    mState = cTaskState_Dead;
    mTreeNode.detachAll();
    sead::ListImpl* list = mList;
    if (list) {
        mList = NULL;
        mListNode.erase();
        list->mCount--;
    }
}

void sead::TaskBase::attachMethod_(s32 methodType, sead::MethodTreeNode* node)
{
    sead::MethodTreeMgr* methodTreeMgr = mTaskMgr->mParentFramework->mMethodTreeMgr;
    methodTreeMgr->attachMethod(methodType, node);
}

void sead::MethodTreeNode::pushBackChild(sead::MethodTreeNode* child)
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (criticalSection) criticalSection->lock();
    child->mTreeNode.detachSubTree();
    child->mCriticalSection = mCriticalSection;
    sead::TreeNode* child2 = child->mTreeNode.mChild;
    if (child2) {
        s32 v4 = field<s32>(child2, 0x10);
        if (v4 != 0) {
            sead::CriticalSection* criticalSection2 = mCriticalSection;
            field<s32>(v4, 0x3C) = (s32)criticalSection2;
            s32 v5 = field<s32>(v4, 0x14);
            if (v5 != 0) {
                sead::MethodTreeNode* methodTreeNode = (sead::MethodTreeNode*)field<s32>(v5, 0x10);
                if (methodTreeNode) sead::MethodTreeNode::attachCriticalSectionRec_(methodTreeNode, criticalSection2);
            }
            s32 v8 = field<s32>(v4, 0x18);
            if (v8 != 0) {
                sead::MethodTreeNode* methodTreeNode2 = (sead::MethodTreeNode*)field<s32>(v8, 0x10);
                if (methodTreeNode2) sead::MethodTreeNode::attachCriticalSectionRec_(methodTreeNode2, criticalSection2);
            }
        }
    }
    mTreeNode.pushBackChild(child ? &child->mTreeNode : NULL);
    sead::CriticalSection* criticalSection3 = mCriticalSection;
    if (!criticalSection3) return;
    criticalSection3->unlock();
}

sead::MethodTreeMgr* sead::TaskBase::getMethodTreeMgr_()
{
    return mTaskMgr->mParentFramework->mMethodTreeMgr;
}

sead::TaskBase::TaskBase(const sead::TaskConstructArg& arg, const char* name)
{
    mTreeData = this;
    mName.mStringTop = (const char*)data_003A27B4;
    mParameter = (sead::TaskParameter*)arg.mParameter;
    mFlags = 0;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    sead::HeapArray* heapArray = arg.mHeapArray;
    f32 heaps = flt((s32)heapArray->mHeaps[1]);
    f32 heaps2 = flt((s32)heapArray->mHeaps[2]);
    f32 heaps3 = flt((s32)heapArray->mHeaps[3]);
    f32 x5 = field<f32>(heapArray, 0x10);
    f32 primaryHeapIndex = flt(heapArray->mPrimaryHeapIndex);
    (f32&)mHeapArray.mHeaps[0] = flt((s32)heapArray->mHeaps[0]);
    (f32&)mHeapArray.mHeaps[1] = heaps;
    (f32&)mHeapArray.mHeaps[2] = heaps2;
    (f32&)mHeapArray.mHeaps[3] = heaps3;
    field<f32>(this, 0x54) = x5;
    (f32&)mHeapArray.mPrimaryHeapIndex = primaryHeapIndex;
    mTaskMgr = arg.mTaskMgr;
    mClassID.mType = 0;
    mClassID.mFactory = NULL;
    mState = cTaskState_Created;
    mTag = 1;
    mName.mStringTop = name;
}

// Does nothing while another thread works on the method tree.
void sead::TaskMgr::tryDestroyTaskSync(sead::TaskBase* task)
{
    if (!mParentFramework->mMethodTreeMgr->mCriticalSection.tryLock()) return;
    destroyTaskSync(task);
    mParentFramework->mMethodTreeMgr->mCriticalSection.unlock();
}

void sead::TaskBase::enterCommon()
{
    attachCalcImpl();
    attachDrawImpl();
    pauseCalc(false);
    pauseDraw(false);
    enter();
}

void sead::TaskBase::attachCalcAndDraw()
{
    attachCalcImpl();
    attachDrawImpl();
}

void sead::TaskBase::exit()
{

}

void sead::TaskBase::enter()
{

}

void sead::TaskBase::onEvent(const sead::TaskEvent& event)
{

}

void sead::TaskBase::prepare()
{

}

sead::TreeNode* sead::TreeNode::pushBackChild(sead::TreeNode* node)
{
    sead::TreeNode* parent = node;
    parent->detachSubTree();
    sead::TreeNode* child = mChild;
    if (!child) {
        mChild = node;
        node->mParent = this;
    } else {
        node->detachSubTree();
        sead::TreeNode* next = child->mNext;
        while (next) {
            child = next;
            next = next->mNext;
        }
        child->mNext = node;
        node->mPrev = child;
        parent = child->mParent;
        node->mParent = parent;
    }
    return parent;
}
