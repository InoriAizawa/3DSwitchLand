#include "Layout/ButtonGroupReset.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Scene/Scene.hpp"
#include "Types.hpp"

void ButtonBack::setActive(bool isActive)
{
    mIsDecided = false;
    mIsEnableB = isActive;
    ButtonGroup* button = mButton;
    if (!isActive) {
        button->invalidateButtons();
        return;
    }
    button->resetButtons();
}

void ButtonGroup::invalidateButtons()
{
    ButtonCursor* cursor = mCursor;
    if (cursor) rp::tryKill(cursor);
    mIsCursorDisabled = true;
    ButtonGroupEntry** p = mEntries.ptrs();
    while (p != &mEntries.ptrs()[mEntries.mPtrNum]) {
        ((*p)->mButton)->invalidateTouch();
        p = &p[1];
    }
}

void ButtonGroup::reset()
{
    mSelectedId = (mEntries.at(0))->mIdSet->mId;
    resetButtons();
}

void ButtonGroup::resetButtons()
{
    ButtonGroupEntry** p2;
    ButtonGroupEntry** p3;
    mIsCursorDisabled = false;
    ButtonGroupEntry** p = mEntries.ptrs();
    for (;;) {
        p2 = mEntries.ptrs();
        p3 = &p2[mEntries.mPtrNum];
        if (p == p3) break;
        ButtonBase* button = (*p)->mButton;
        button->release();
        ((*p)->mButton)->validateTouch();
        p = &p[1];
    }
    s32 selectedId = mSelectedId;
    for (;;) {
        if (p2 != p3) {
            if ((*p2)->mIdSet->mId == selectedId) break;
            p2 = &p2[1];
            continue;
        }
        return;
    }
    ButtonGroupEntry* buttonGroupEntry = findEntry(selectedId);
    ButtonBase* button2 = buttonGroupEntry->mButton;
    if (((ButtonBase_14&)*button2).isDisabled()) return;
    moveCursor(mSelectedId, 0);
}
