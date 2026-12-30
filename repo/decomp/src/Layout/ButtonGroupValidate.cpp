#include "Layout/ButtonGroupValidate.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Types.hpp"

void ButtonGroup::validateButtons()
{
    ButtonGroupEntry** entryPtr;
    ButtonGroupEntry** entriesEnd;
    mIsCursorDisabled = false;
    ButtonGroupEntry** validateEntryPtr = mEntries.ptrs();
    for (;;) {
        entryPtr = mEntries.ptrs();
        entriesEnd = &entryPtr[mEntries.mPtrNum];
        if (validateEntryPtr == entriesEnd) break;
        ((*validateEntryPtr)->mButton)->validateTouch();
        validateEntryPtr = &validateEntryPtr[1];
    }
    s32 selectedId = mSelectedId;
    for (;;) {
        if (entryPtr != entriesEnd) {
            if ((*entryPtr)->mIdSet->mId == selectedId) break;
            entryPtr = &entryPtr[1];
            continue;
        }
        return;
    }
    ButtonGroupEntry* buttonGroupEntry = findEntry(selectedId);
    ButtonBase* button = buttonGroupEntry->mButton;
    if (((ButtonBase_14&)*button).isDisabled()) return;
    moveCursor(mSelectedId, 0);
}

s32 rp::getPlayerLeftNum()
{
    return rp::getPlayerLeftNum(getGameDataHolder()->getCurrentFile());
}
