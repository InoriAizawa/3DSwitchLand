#include "Layout/ButtonGroupAddButton.hpp"

#include "Enemy/HitSensor.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonCreate.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool rp::isPlayerHipDrop(al::HitSensor* playerSensor)
{
    s32 stateInfo = field<s32>(playerSensor->mParentActor, 0x98);
    return vcall<bool>(stateInfo, 0x18);
}

bool al::isMsgPlayerFloorTouch(u32 msg)
{
    return (s32)msg == 0x1B ? 1 : 0;
}

void ButtonInitInfo::set(const char* paneName, const char* name, s32 id, const char* seName)
{
    mSeMax = 4;
    mSeName = seName;
    mPaneName = paneName;
    mName = name;
    mId = id;
}

ButtonBase* ButtonGroup::addButton(al::LayoutActor* layout, const ButtonInitInfo& info)
{
    void* entry;
    ButtonBase* buttonBase = rp::createButton(layout, info.mPaneName, info.mName, info.mIsNoTouch, info.mIsStartAppear);
    if (!info.mIdSet) {
        entry = new ButtonGroupEntry(buttonBase, info.mId);
    } else {
        entry = operator new(8);
        void* entryBuffer = entry;
        if (entryBuffer) {
            ButtonIdSet* idSet = new ButtonIdSet(*info.mIdSet);
            entry = entryBuffer;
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
