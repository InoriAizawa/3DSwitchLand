#include "Library/Sead/TreeNodeClear.hpp"
#include "Types.hpp"

void sead::TreeNode::detachAll()
{
    detachSubTree();
    sead::TreeNode* child = mChild;
    while (child) {
        sead::TreeNode* detached = child;
        child = child->mNext;
        detached->clearChildLinksRecursively_();
        detached->mPrev = NULL;
        detached->mNext = NULL;
        detached->mChild = NULL;
        detached->mParent = NULL;
    }
    mPrev = NULL;
    mNext = NULL;
    mChild = NULL;
    mParent = NULL;
}
