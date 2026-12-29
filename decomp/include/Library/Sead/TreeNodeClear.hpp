#pragma once


namespace sead { class TreeNode; }

// 0x10 bytes, as far as is known
class sead::TreeNode
{
public:
    TreeNode(); // 0028CBF8
    void detachSubTree(); // 00222970
    void pushFrontChild(sead::TreeNode* node); // 002F2ACC
    sead::TreeNode* pushBackChild(sead::TreeNode* node); // 002F2A6C
    void detachAll(); // 0022287C
    void clearChildLinksRecursively_(); // 002F2B0C

    sead::TreeNode* mParent; // 0
    sead::TreeNode* mChild; // 4
    sead::TreeNode* mNext; // 8
    sead::TreeNode* mPrev; // C
};
