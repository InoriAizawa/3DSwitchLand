#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskState.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::TaskMgr::calcDestruction_()
{
    mMethodTreeNode.call();
    if (!((sead::CriticalSection*)this)->tryLock()) return;
    sead::ListNode* node = mActiveList.mStartEnd.mNext;
    while ((s32)node != (s32)&mActiveList) {
        sead::TaskBase* task = (sead::TaskBase*)field<s32>(node, 0x8);
        node = node->mNext;
        if ((task->mFlags & 2) != 0) {
            ((sead::CriticalSection*)this)->lock();
            s32 flags = task->mFlags;
            if ((flags & 2) != 0 && (flags & 4) != 0 && task->mState == cTaskState_Running) {
                for (;;) {
                    sead::TreeNode* child = task->mTreeNode.mChild;
                    if (!child) break;
                    if (!isDestroyable_((sead::TaskBase*)field<s32>(child, 0x10))) goto L21;
                }
                ((sead::CriticalSection*)this)->unlock();
                changeTaskState_(task, cTaskState_Destroyable);
                continue;
            }
        L21:;
            ((sead::CriticalSection*)this)->unlock();
        }
    }
    sead::ListNode* destroyableNode = mDestroyableList.mStartEnd.mNext;
    while ((s32)destroyableNode != (s32)&mDestroyableList) {
        sead::TaskBase* destroyableTask = (sead::TaskBase*)field<s32>(destroyableNode, 0x8);
        destroyableTask->detachCalcImpl();
        destroyableTask->detachDrawImpl();
        destroyableTask->mTreeNode.detachAll();
        destroyTaskSync(destroyableTask);
        destroyableNode = mDestroyableList.mStartEnd.mNext;
    }
    ((sead::CriticalSection*)this)->unlock();
}
