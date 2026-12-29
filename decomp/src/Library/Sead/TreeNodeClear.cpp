#include "Library/Sead/TreeNodeClear.hpp"

#include "Types.hpp"

void sead::TreeNode::clearChildLinksRecursively_()
{
    sead::TreeNode* child = mChild;
    while (child) {
        sead::TreeNode* node = child;
        child = child->mNext;
        node->clearChildLinksRecursively_();
        node->mPrev = NULL;
        node->mNext = NULL;
        node->mChild = NULL;
        node->mParent = NULL;
    }
}
