#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/CameraMenu.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

ButtonGroup::ButtonGroup(al::LayoutInitInfo* info, bool isUseCursor, bool isCursorTop)
{
    void* p;
    mEntries.mPtrNum = 0;
    mEntries.mPtrNumMax = 0;
    mEntries.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mEntries)->setBuffer(8, (u8*)this + 0x14);
    mSelectedId = -1;
    if (!isUseCursor) {
        p = NULL;
    } else {
        p = new ButtonCursor(*info, isCursorTop);
    }
    mCursor = (ButtonCursor*)p;
    mIsCursorDisabled = false;
    mIsCursorTop = isCursorTop;
    mIsUseCursor = isUseCursor;
    initNerve(&sButtonGroupNrvActive, 0);
}
