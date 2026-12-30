#include "Library/Sead/StrTreeMap.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/TreeMapNodeColor.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/RootTask.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::isEqualString(const sead::SafeString& a, const sead::SafeString& b)
{
    const char* text1 = a.cstr();
    const char* text2 = b.cstr();
    s32 letter1 = (s8)*text1;
    const char* next1 = &text1[1];
    const char* next2 = &text2[1];
    if (letter1 == (s8)*text2) {
        while (letter1 != 0) {
            letter1 = (s8)*next1;
            next1 = &next1[1];
            s32 letter2 = (s8)*next2;
            next2 = &next2[1];
            if (letter1 != letter2) return false;
        }
        return true;
    }
    return false;
}

// Below zero if the first one comes first in the alphabet, above zero if the second one does.
static s32 compareText(const sead::SafeString& a, const sead::SafeString& b)
{
    enum { cMaximumLength = 0xFFFF };

    a.assureTermination();
    const char* top = a.cstr();
    const char* otherTop = b.cstr();
    if (top == otherTop) return 0;
    top = a.mStringTop;
    for (s32 i = 0; i < cMaximumLength; i++) {
        const s8 letter = top[i];
        const s8 otherLetter = otherTop[i];
        if (letter == '\0' && otherLetter == '\0') return 0;
        if (letter == '\0') return -1;
        if (otherLetter == '\0') return 1;
        if (letter < otherLetter) return -1;
        if (letter > otherLetter) return 1;
    }
    return 0;
}

static bool isRed(sead::StrTreeMapNode* node)
{
    return node != NULL && node->mColor == cTreeMapNodeColor_Red;
}

static sead::StrTreeMapNode* rotateLeft(sead::StrTreeMapNode* node)
{
    sead::StrTreeMapNode* top = node->mRight;
    node->mRight = top->mLeft;
    top->mLeft = node;
    top->mColor = node->mColor;
    node->mColor = cTreeMapNodeColor_Red;
    return top;
}

static sead::StrTreeMapNode* rotateRight(sead::StrTreeMapNode* node)
{
    sead::StrTreeMapNode* top = node->mLeft;
    node->mLeft = top->mRight;
    top->mRight = node;
    top->mColor = node->mColor;
    node->mColor = cTreeMapNodeColor_Red;
    return top;
}

static void flipColor(sead::StrTreeMapNode* node)
{
    node->mColor = node->mColor == cTreeMapNodeColor_Black ? cTreeMapNodeColor_Red : cTreeMapNodeColor_Black;
}

sead::StrTreeMapNode* sead::StrTreeMap::insert(sead::StrTreeMapNode* root, sead::StrTreeMapNode* node)
{
    if (root == NULL) {
        node->mColor = cTreeMapNodeColor_Red;
        node->mLeft = NULL;
        node->mRight = NULL;
        return node;
    }

    s32 order = compareText(node->mKey, root->mKey);
    if (order < 0) {
        root->mLeft = insert(root->mLeft, node);
    } else if (order > 0) {
        root->mRight = insert(root->mRight, node);
    } else {
        if (root != node) {
            node->mRight = root->mRight;
            node->mLeft = root->mLeft;
            node->mColor = root->mColor;
            vcall<void>(root, 0x8);                                         // erase()
        }
        root = node;
    }

    if (isRed(root->mRight) && !isRed(root->mLeft)) root = rotateLeft(root);
    if (isRed(root->mLeft) && isRed(root->mLeft->mLeft)) root = rotateRight(root);
    if (isRed(root->mLeft) && isRed(root->mRight)) {
        flipColor(root);
        flipColor(root->mLeft);
        flipColor(root->mRight);
    }
    return root;
}

RootTask* Application::getRootTask()
{
    return (RootTask*)mFramework->mTaskMgr->mRootTask;
}

Application* al::getApplication()
{
    return sApplication;
}
