#include "Layout/CameraMenu.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonCreate.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonHold.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Layout/ButtonSelectable.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Nerve/CameraMenuNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nw/Pane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

CameraMenu::CameraMenu(al::LayoutInitInfo* a1)
    : al::LayoutActor("\203\112\203\201\203\211\203\201\203\152\203\205\201\133" /* カメラメニュー */)
{
    mButtons = NULL;
    mIsEnabled = true;
    mIsPadUsed = false;
    al::initLayoutActor(this, *a1, "CameraMenu", NULL);
    ButtonGroup* buttonGroup = rp::createButtonGroup(a1);
    mButtons = buttonGroup;
    rp::addHoldButton(buttonGroup, this, "Button3", "\203\173\203\136\203\223\201\106\215\266\211\361\223\135" /* ボタン：左回転 */, 0, "CameraMenuButton");
    rp::addHoldButton(mButtons, this, "Button4", "\203\173\203\136\203\223\201\106\211\105\211\361\223\135" /* ボタン：右回転 */, 1, "CameraMenuButton");
    al::initLayoutAudioKeeper(this, "CameraMenu", 4);
    initNerve(&sCameraMenuNrvWait, 0);
    al::LayoutActor::appear();
}

ButtonIdSet::ButtonIdSet(const ButtonIdSet& other)
{
    mId = other.mId;
    mUpId = other.mUpId;
    mDownId = other.mDownId;
    mLeftId = other.mLeftId;
    mRightId = other.mRightId;
}

void ButtonGroup::resume()
{
    al::setNerve((al::LiveActor*)this, &sButtonGroupNrvActive);
}

void ButtonGroup::start()
{
    sead::Vector2f cursorCenter;
    sead::Vector2f cursorSize;
    F2 q1;
    F2 q2;
    if (mSelectedId < 0) mSelectedId = (mEntries.at(0))->mIdSet->mId;
    resetButtons();
    ButtonGroupEntry** p = mEntries.ptrs();
    while (p != &mEntries.ptrs()[mEntries.mPtrNum]) {
        ButtonBase* entryButton = (*p)->mButton;
        entryButton->start();
        p = &p[1];
    }
    s32 selectedId = mSelectedId;
    ButtonCursor* cursor = mCursor;
    if (cursor && !mIsCursorDisabled && !cursor->mIsAlive) {
        ButtonGroupEntry* buttonGroupEntry = findEntry(selectedId);
        ButtonBase* button2 = buttonGroupEntry->mButton;
        ((ButtonSelectable&)*button2).trySelect(false, false);
        q1 = button2->getSize();
        f32 size2 = q1.v[0];
        f32 size3 = q1.v[1];
        cursorSize.x = size2;
        cursorSize.y = size3;
        q2 = button2->getCenter();
        f32 center2 = q2.v[0];
        f32 center3 = q2.v[1];
        cursorCenter.x = center2;
        cursorCenter.y = center3;
        mCursor->appearAt(cursorCenter, cursorSize);
    }
    al::setNerve((al::LiveActor*)this, &sButtonGroupNrvActive);
}

ButtonBase* ButtonGroup::addHoldButton(al::LayoutActor* layout, const ButtonInitInfo& info)
{
    void* entry;
    ButtonBase* buttonBase = rp::createHoldButton(layout, info.mPaneName, info.mName, info.mIsNoTouch);
    if (!info.mIdSet) {
        entry = new ButtonGroupEntry(buttonBase, info.mId);
    } else {
        entry = operator new(8);
        void* newEntry = entry;
        if (newEntry) {
            ButtonIdSet* idSet = new ButtonIdSet(*info.mIdSet);
            entry = newEntry;
            field<s32>(entry, 0x0) = (s32)buttonBase;
            field<s32>(entry, 0x4) = (s32)idSet;
        }
    }
    mEntries.pushBack((ButtonGroupEntry*)entry);
    const char* seName = info.mSeName;
    if (seName) buttonBase->initAudioKeeper(seName, info.mSeMax);
    mSelectedId = (mEntries.at(0))->mIdSet->mId;
    return buttonBase;
}

void rp::addHoldButton(ButtonGroup* group, al::LayoutActor* layout, const char* paneName, const char* name, s32 id, const char* seName)
{
    ButtonInitInfo buttonInitInfo;
    buttonInitInfo.mPaneName = NULL;
    buttonInitInfo.mName = NULL;
    buttonInitInfo.mId = -1;
    buttonInitInfo.mIsNoTouch = false;
    buttonInitInfo.mIsStartAppear = false;
    buttonInitInfo.mIdSet = NULL;
    buttonInitInfo.mSeName = NULL;
    buttonInitInfo.mSeMax = 0;
    buttonInitInfo.set(paneName, name, id, seName);
    group->addHoldButton(layout, buttonInitInfo);
}

ButtonBase* rp::createHoldButton(al::LayoutActor* layout, const char* paneName, const char* name, bool isNoTouch)
{
    void* newTouch;
    al::createPaneGroup(layout, paneName, 2);
    sead::FormatFixedSafeString<64> boxPaneName("Box%s", paneName);
    nw::lyt::Pane* pane = al::getPane(layout, boxPaneName.cstr());
    if (!isNoTouch) {
        newTouch = new ButtonTouch(pane);
    } else {
        newTouch = operator new(32);
        if (newTouch) {
            new (newTouch) ButtonTouch(pane);
            field<s32>(newTouch, 0x0) = (s32)data_003CEF50;
        }
    }
    void* touch = newTouch;
    ButtonPaneAnim* anim = new ButtonPaneAnim(layout, paneName);
    return new ButtonHold((ButtonTouch*)touch, anim, name);
}
