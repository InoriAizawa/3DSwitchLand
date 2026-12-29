#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003A278C[];

void sead::MethodTreeNode::detachAll()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    mCriticalSection = NULL;
    sead::TreeNode* child = mTreeNode.mChild;
    if (child) {
        sead::MethodTreeNode* childNode = (sead::MethodTreeNode*)field<s32>(child, 0x10);
        if (childNode) sead::MethodTreeNode::attachCriticalSectionRec_(childNode, NULL);
    }
    sead::TreeNode* next = mTreeNode.mNext;
    sead::TreeNode* treeNode = next;
    s32 v3 = 0;
    if ((u32)(s32)treeNode != (u32)v3) {
        sead::MethodTreeNode* nextNode = (sead::MethodTreeNode*)field<s32>(next, 0x10);
        treeNode = (sead::TreeNode*)nextNode;
        v3 = 0;
        if ((u32)(s32)treeNode != (u32)v3) sead::MethodTreeNode::attachCriticalSectionRec_(nextNode, NULL);
    }
    mCriticalSection = criticalSection;
    if (criticalSection) criticalSection->lock();
    mTreeNode.detachAll();
    sead::CriticalSection* criticalSection2 = mCriticalSection;
    if (criticalSection2) criticalSection2->unlock();
    mCriticalSection = NULL;
}

// A pause flag of 1 stops the node itself, 2 its children.
sead::MethodTreeNode::MethodTreeNode(sead::CriticalSection* criticalSection)
{
    mName.mStringTop = "";
    mTreeData = this;
    mPauseFlag = 0;
    mCriticalSection = criticalSection;
    mPauseFlagCallback = NULL;
    unk4C = 0;
    if (&mDelegate) {
        mDelegate.mObject = NULL;
        copy<2>(&mDelegate.mFunction, (void*)data_003A278C);
    }
}

sead::MethodTreeNode::~MethodTreeNode()
{
    detachAll();
}
