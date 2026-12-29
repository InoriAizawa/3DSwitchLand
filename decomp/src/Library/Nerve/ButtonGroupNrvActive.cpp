#include "Library/Nerve/ButtonGroupNrvActive.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonSelectable.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonCursorNrvAppear.hpp"
#include "Library/Nerve/ButtonCursorNrvPush.hpp"
#include "Library/Nerve/ButtonCursorNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/WorldOpen.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ButtonGroup::updateSelect()
{
    if (mCursor && !mIsCursorDisabled) {
        ButtonGroupEntry** entry = mEntries.ptrs();
        while (entry != &mEntries.ptrs()[mEntries.mPtrNum]) {
            ButtonBase* button = (*entry)->mButton;
            if (((ButtonBase_14&)*button).isDeciding()) return;
            entry = &entry[1];
        }
        ButtonGroupEntry** pushedEntry = mEntries.ptrs();
        s32 id = -1;
        for (;;) {
            if (pushedEntry != &mEntries.ptrs()[mEntries.mPtrNum]) {
                ButtonBase* button2 = (*pushedEntry)->mButton;
                if (((ButtonBase_14&)*button2).isPushed()) break;
                pushedEntry = &pushedEntry[1];
                continue;
            }
            updatePadSelect();
            if (id == -1) goto L39;
        L31:;
            if (mSelectedId != id) {
                mSelectedId = id;
                moveCursor(id, 1);
            }
        L39:;
            ButtonGroupEntry** p3 = mEntries.ptrs();
            s32 v9 = 0;
            while (p3 != &mEntries.ptrs()[mEntries.mPtrNum]) {
                ButtonBase* button3 = (*p3)->mButton;
                if (((ButtonBase_14&)*button3).isPushOut()) {
                    v9 = 1;
                    break;
                }
                p3 = &p3[1];
            }
            if (id != -1) {
                mCursor->startPush();
                return;
            }
            if (v9 == 0) return;
            ButtonCursor* cursor = mCursor;
            if (!al::isNerve((al::LiveActor*)cursor, &sButtonCursorNrvPush) || !cursor->mIsAlive) return;
            al::setNerve((al::LiveActor*)cursor, &sButtonCursorNrvWait);
            return;
        }
        id = (*pushedEntry)->mIdSet->mId;
        if (id != -1) goto L31;
        updatePadSelect();
        goto L39;
    }
}

void ButtonSelectable::tryUnselect()
{
    if (isSelectable()) {
        onUnselect();
        mIsSelected = false;
    }
}

// The direction is 0 up, 1 down, 2 left, 3 right.
s32 ButtonGroup::findNeighborId(s32 id, s32 direction)
{
    s32 idOffset;
    s32 v2;
    ButtonGroupEntry* foundEntry;
    ButtonGroupEntry* foundNeighbor;
    if (direction == 0) {
        idOffset = 4;
    } else if (direction == 1) {
        idOffset = 8;
    } else if (direction == 2) {
        idOffset = 0xC;
    } else {
        if (direction != 3) {
            v2 = 0;
            return v2;
        }
        idOffset = 16;
    }
    s32 neighborId = id;
L12:;
    for (;;) {
        ButtonGroupEntry** neighborEntry = mEntries.ptrs();
        ButtonGroupEntry** entry = neighborEntry;
        ButtonGroupEntry** entryEnd = &neighborEntry[mEntries.mPtrNum];
        for (;;) {
            if (entry != entryEnd) {
                if ((*entry)->mIdSet->mId == neighborId) break;
                entry = &entry[1];
                continue;
            }
            foundEntry = NULL;
        L21:;
            neighborId = field<s32>(foundEntry->mIdSet, idOffset);
            if (neighborId == id || neighborId < 0) goto L27;
            for (;;) {
                if (neighborEntry != entryEnd) {
                    if ((*neighborEntry)->mIdSet->mId == neighborId) break;
                    neighborEntry = &neighborEntry[1];
                    continue;
                }
                foundNeighbor = NULL;
            L34:;
                ButtonBase* button = foundNeighbor->mButton;
                if (((ButtonBase_14&)*button).isDisabled()) goto L12;
                return neighborId;
            }
            foundNeighbor = *neighborEntry;
            goto L34;
        }
        foundEntry = *entry;
        goto L21;
    }
L27:;
    v2 = id;
    return v2;
}

sead::Vector3f* al::isPadTriggerLeftStickDown(s32 a1)
{
    return (sead::Vector3f*)al::isPadTrigger(a1, 0x200000);
}

sead::Vector3f* al::isPadTriggerLeftStickUp(s32 a1)
{
    return (sead::Vector3f*)al::isPadTrigger(a1, 0x100000);
}

void ButtonCursor::appearAt(const sead::Vector2f& center, const sead::Vector2f& size)
{
    setRect(center, size);
    if (mIsAlive) return;
    al::setNerve((al::LiveActor*)this, &sButtonCursorNrvAppear);
    al::LayoutActor::appear();
}

F2 ButtonBase::getCenter()
{
    sead::Vector3f* vector3f = &mTouch->mCenter;
    return pack(vector3f->x, vector3f->y);
}

F2 ButtonBase::getSize()
{
    sead::Vector2f* vector2f = &mTouch->mSize;
    return pack(vector2f->x, vector2f->y);
}

void ButtonSelectable::trySelect(bool isKeepAnim, bool isSe)
{
    if (isSelectable()) {
        onSelect(isKeepAnim, isSe);
        mIsSelected = true;
    }
}

void ButtonGroup::updatePadSelect()
{
    s32 neighborId;
    s32 nextId;
    s32 enabledId;
    if (al::isPadTriggerLeft(0) || al::isPadTriggerLeftStickLeft(0) || al::isPadTriggerRight(0) || al::isPadTriggerLeftStickRight(0) || al::isPadTriggerUp(0) || al::isPadTriggerLeftStickUp(0) || al::isPadTriggerDown(0) || al::isPadTriggerLeftStickDown(0)) {
        ButtonGroupEntry** entry = mEntries.ptrs();
        ButtonGroupEntry** entryEnd = &entry[mEntries.mPtrNum];
        while (entry != entryEnd) {
            ButtonIdSet* idSet = (*entry)->mIdSet;
            if (idSet->mUpId != -1 || idSet->mDownId != -1 || idSet->mLeftId != -1 || idSet->mRightId != -1) {
                if (!al::isPadTriggerUp(0) && !al::isPadTriggerLeftStickUp(0)) {
                    if (!al::isPadTriggerDown(0) && !al::isPadTriggerLeftStickDown(0)) {
                        if (!al::isPadTriggerLeft(0) && !al::isPadTriggerLeftStickLeft(0)) {
                            if (!al::isPadTriggerRight(0) && !al::isPadTriggerLeftStickRight(0)) return;
                            neighborId = findNeighborId(mSelectedId, 3);
                        } else {
                            neighborId = findNeighborId(mSelectedId, 2);
                        }
                    } else {
                        neighborId = findNeighborId(mSelectedId, 1);
                    }
                } else {
                    neighborId = findNeighborId(mSelectedId, 0);
                }
                if (neighborId == -1) return;
                ButtonGroupEntry* buttonGroupEntry5 = findEntry(mSelectedId);
                ((ButtonSelectable&)*buttonGroupEntry5->mButton).tryUnselect();
                moveCursor(neighborId, 1);
                mSelectedId = neighborId;
                return;
            }
            entry = &entry[1];
        }
        if (!al::isPadTriggerUp(0) && !al::isPadTriggerLeftStickUp(0)) {
            if (!al::isPadTriggerDown(0) && !al::isPadTriggerLeftStickDown(0)) return;
            ButtonGroupEntry* buttonGroupEntry = findEntry(mSelectedId);
            ((ButtonSelectable&)*buttonGroupEntry->mButton).tryUnselect();
            nextId = mSelectedId + 1;
            if (mEntries.mPtrNum <= nextId) nextId = 0;
            ButtonGroupEntry* buttonGroupEntry2 = findEntry(nextId);
            ButtonBase* button = buttonGroupEntry2->mButton;
            if (!((ButtonBase_14&)*button).isDisabled()) goto LCC;
            enabledId = findNextEnabledId(nextId);
        } else {
            ButtonGroupEntry* buttonGroupEntry3 = findEntry(mSelectedId);
            ((ButtonSelectable&)*buttonGroupEntry3->mButton).tryUnselect();
            nextId = mSelectedId - 1;
            if (nextId < 0) nextId = mEntries.mPtrNum - 1;
            ButtonGroupEntry* buttonGroupEntry4 = findEntry(nextId);
            ButtonBase* button2 = buttonGroupEntry4->mButton;
            if (!((ButtonBase_14&)*button2).isDisabled()) goto LCC;
            enabledId = findPrevEnabledId(nextId);
        }
        nextId = enabledId;
    LCC:;
        mSelectedId = nextId;
        moveCursor(nextId, 1);
    }
}

void ButtonGroup::moveCursor(s32 id, s32 isMoved)
{
    sead::Vector2f center;
    sead::Vector2f size;
    F2 q1;
    F2 q2;
    s32 selectedId = mSelectedId;
    if (selectedId > 0) {
        ButtonGroupEntry* selectedEntry = findEntry(selectedId);
        ((ButtonSelectable&)*selectedEntry->mButton).trySelect(false, false);
    }
    if (mCursor && !mIsCursorDisabled) {
        ButtonGroupEntry* entry = findEntry(id);
        ButtonBase* button = entry->mButton;
        ((ButtonSelectable&)*button).trySelect(false, isMoved);
        q1 = button->getSize();
        f32 size3 = q1.v[0];
        f32 size4 = q1.v[1];
        size.x = size3;
        size.y = size4;
        q2 = button->getCenter();
        f32 center3 = q2.v[0];
        f32 center4 = q2.v[1];
        center.x = center3;
        center.y = center4;
        mCursor->appearAt(center, size);
    }
}

ButtonGroupEntry* ButtonGroup::findEntry(s32 id)
{
    ButtonGroupEntry** entry = mEntries.ptrs();
    ButtonGroupEntry** entryEnd = &entry[mEntries.mPtrNum];
    for (;;) {
        if (entry == entryEnd) return NULL;
        if ((*entry)->mIdSet->mId == id) break;
        entry = &entry[1];
    }
    return *entry;
}

s32 ButtonGroup::findNextEnabledId(s32 id)
{
    ButtonGroup* self = this;
    s32 nextId;
    for (;;) {
        ButtonGroup* buttonGroup = self;
        nextId = id + 1;
        if (self->mEntries.mPtrNum <= nextId) nextId = 0;
        ButtonGroupEntry* entry = buttonGroup->findEntry(nextId);
        ButtonBase* button = entry->mButton;
        if (!((ButtonBase_14&)*button).isDisabled()) break;
        id = nextId;
        self = buttonGroup;
    }
    return nextId;
}

s32 ButtonGroup::findPrevEnabledId(s32 id)
{
    ButtonGroup* self = this;
    s32 prevId;
    for (;;) {
        ButtonGroup* buttonGroup = self;
        prevId = id - 1;
        if (prevId < 0) prevId = buttonGroup->mEntries.mPtrNum - 1;
        ButtonGroupEntry* entry = buttonGroup->findEntry(prevId);
        ButtonBase* button = entry->mButton;
        if (!((ButtonBase_14&)*button).isDisabled()) break;
        id = prevId;
        self = buttonGroup;
    }
    return prevId;
}

void ButtonGroupNrvActive::execute(al::NerveKeeper* a1)
{
    ButtonGroup* host = (ButtonGroup*)a1->mHost;
    host->updateSelect();
    ButtonGroupEntry** p = host->mEntries.ptrs();
    while (p != &host->mEntries.ptrs()[host->mEntries.mPtrNum]) {
        ((*p)->mButton)->updateNerve();
        p = &p[1];
    }
    if (host->mIsUseCursor && al::isPadTriggerA(0)) {
        s32 selectedId = host->mSelectedId;
        if (selectedId >= 0) {
            ButtonGroupEntry* buttonGroupEntry = host->findEntry(selectedId);
            ButtonBase* button = buttonGroupEntry->mButton;
            button->decide();
        }
    }
}
