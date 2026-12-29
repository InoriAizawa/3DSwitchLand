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
