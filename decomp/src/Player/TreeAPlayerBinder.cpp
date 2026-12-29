#include "Player/TreeAPlayerBinder.hpp"

#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvWait.hpp"
#include "MapObj/TreeA.hpp"
#include "Types.hpp"

void TreeAPlayerBinder::init()
{
    initNerve(&sTreeAPlayerBinderNrvWait, 0);
}

TreeAPlayerBinder::TreeAPlayerBinder(TreeA* tree)
{
    mPuppet = NULL;
    mTree = tree;
    mCatchHeight = 0.0f;
    mHeight = 0.0f;
    mAngle = 0.0f;
}
