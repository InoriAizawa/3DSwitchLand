#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"

#include "Layout/WipeRing.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

bool al::isPaneGroupAnimEnd(al::LayoutActor* layout, const char* groupName, s32 index)
{
    al::LayoutPaneGroup* layoutPaneGroup = layout->mLayoutKeeper->findPaneGroup(groupName);
    return ((u32)layoutPaneGroup->mAnimators.mPtrNum > (u32)index ? (al::LayoutAnimator*)layoutPaneGroup->mAnimators.mPtrs[index] : NULL)->isAnimEnd();
}

al::Nerve* al::NerveActionCtrl::findNerve(const char* actionName)
{
    al::NerveAction* actions;
    s32 i = 0;
    if (mActionNum > 0) {
        for (;;) {
            actions = mActions[i];
            if (al::isEqualString(actions->getActionName(), actionName)) break;
            i++;
            if (mActionNum <= i) return NULL;
        }
        return (al::Nerve*)actions;
    }
    return NULL;
}
