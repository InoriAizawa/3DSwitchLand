#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonSelectable.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void ButtonGroup::startFromFirst()
{
    sead::Vector2f center;
    sead::Vector2f size;
    F2 q1;
    F2 q2;
    mSelectedId = (mEntries.at(0))->mIdSet->mId;
    resetButtons();
    ButtonGroupEntry** p = mEntries.ptrs();
    while (p != &mEntries.ptrs()[mEntries.mPtrNum]) {
        ButtonBase* button = (*p)->mButton;
        button->start();
        p = &p[1];
    }
    ButtonCursor* cursor = mCursor;
    s32 selectedId = mSelectedId;
    if (cursor && !mIsCursorDisabled && !cursor->mIsAlive) {
        ButtonGroupEntry* buttonGroupEntry = findEntry(selectedId);
        ButtonBase* button2 = buttonGroupEntry->mButton;
        ((ButtonSelectable&)*button2).trySelect(false, false);
        q1 = button2->getSize();
        f32 size3 = q1.v[0];
        f32 size4 = q1.v[1];
        size.x = size3;
        size.y = size4;
        q2 = button2->getCenter();
        f32 center3 = q2.v[0];
        f32 center4 = q2.v[1];
        center.x = center3;
        center.y = center4;
        mCursor->appearAt(center, size);
    }
    al::setNerve((al::LiveActor*)this, &sButtonGroupNrvActive);
}
