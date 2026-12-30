#include "Library/Sead/TaskDestroyable.hpp"

#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskState.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// A task goes only after all of its children.
bool sead::TaskMgr::isDestroyable_(sead::TaskBase* task)
{
    ((sead::CriticalSection*)this)->lock();
    s32 flags = task->mFlags;
    if ((flags & 2) != 0 && (flags & 4) != 0 && task->mState == cTaskState_Running) {
        for (;;) {
            sead::TreeNode* child = task->mTreeNode.mChild;
            if (!child) break;
            if (!isDestroyable_((sead::TaskBase*)field<s32>(child, 0x10))) goto L14;
        }
        ((sead::CriticalSection*)this)->unlock();
        return true;
    }
L14:;
    ((sead::CriticalSection*)this)->unlock();
    return false;
}
