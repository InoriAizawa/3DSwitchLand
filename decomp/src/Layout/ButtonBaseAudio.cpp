#include "Layout/ButtonBase.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ButtonBase::initAudioKeeper(const sead::SafeString& name, s32 seMax)
{
    mAudioKeeper = al::createAudioKeeper(name, seMax);
}

ButtonGroupEntry::ButtonGroupEntry(ButtonBase* button, s32 id)
{
    mButton = button;
    void* idSet = operator new(0x14);
    if (idSet) {
        field<s32>(idSet, 0x0) = -1;
        field<s32>(idSet, 0x4) = -1;
        field<s32>(idSet, 0x8) = -1;
        field<s32>(idSet, 0xC) = -1;
        field<s32>(idSet, 0x10) = -1;
    }
    mIdSet = (ButtonIdSet*)idSet;
    field<s32>(idSet, 0x0) = id;
}
