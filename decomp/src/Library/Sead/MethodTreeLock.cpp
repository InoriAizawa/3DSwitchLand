#include "Library/Sead/MethodTreeLock.hpp"

#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::MethodTreeNode::attachCriticalSectionRec_(sead::MethodTreeNode* node, sead::CriticalSection* criticalSection)
{
    for (;;) {
        sead::MethodTreeNode* current = node;
        node->mCriticalSection = criticalSection;
        sead::TreeNode* child = node->mTreeNode.mChild;
        sead::CriticalSection* lock = criticalSection;
        if (child) {
            sead::MethodTreeNode* childNode = (sead::MethodTreeNode*)field<s32>(child, 0x10);
            if (childNode) sead::MethodTreeNode::attachCriticalSectionRec_(childNode, lock);
        }
        sead::TreeNode* next = current->mTreeNode.mNext;
        if (!next) break;
        node = (sead::MethodTreeNode*)field<s32>(next, 0x10);
        if (!node) break;
        criticalSection = lock;
    }
}

void sead::TreeNode::detachSubTree()
{
    sead::TreeNode* next = mNext;
    sead::TreeNode* prev = mPrev;
    if (!prev) {
        sead::TreeNode* parent = mParent;
        if (parent) {
            parent->mChild = next;
            mParent = NULL;
        }
        sead::TreeNode* next2 = mNext;
        if (next2) {
            next2->mPrev = mPrev;
            mNext = NULL;
        }
    } else {
        prev->mNext = next;
        sead::TreeNode* next3 = mNext;
        if (next3) {
            next3->mPrev = mPrev;
            mNext = NULL;
        }
        mPrev = NULL;
        mParent = NULL;
    }
}

void LMS_SetMemFuncs(void* allocFunc, void* freeFunc)
{
    sMessageAllocFunc = allocFunc;
    sMessageFreeFunc = freeFunc;
}
