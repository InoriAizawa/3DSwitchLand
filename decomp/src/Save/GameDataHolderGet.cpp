#include "Save/GameDataHolderGet.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/RootTask.hpp"
#include "Types.hpp"

u8* sead::FileDevice::tryLoad(sead::FileLoadArg* arg)
{
    if (!mPermission) return NULL;
    return doLoad_(arg);
}

void MysteryBoxData::setEmpty(s32 worldIndex)
{
    __aeabi_memclr(this, 0x60);
    mStageType = 0xFF;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    mIsEmpty = true;
    mIsReceived = false;
    mIsOpened = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
    mStageType = decideMysteryBoxStageType(worldIndex);
    mTime.setNow();
}

s32 sead::DateTime::setNow()
{
    nn::fnd::DateTime now;
    s32 month;
    nn::fnd::DateTime dateTime;
    s32 year;
    s32 day;
    s32 hour;
    s32 minute;
    s32 second[2];
    nn::fnd::DateTime::getNow(&now);
    dateTime = now;
    field<s32>(second, 0x0) = dateTime.getSecond();
    minute = dateTime.getMinute();
    hour = dateTime.getHour();
    day = dateTime.getDay();
    month = dateTime.getMonth();
    year = dateTime.getYear();
    setUnixTime(year, month, day, hour, minute, *(s32*)second);
    return field<s32>(this, 0x0);
}

GameDataHolder* getGameDataHolder()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem->mGameDataHolder;
}

void* newFromHeap(u32 size, sead::Heap* heap, s32 alignment)
{
    sead::Heap* current = heap;
    if (!current) {
        current = sead::Heap::getCurrent();
        if (!current) return current;
    }
    return (void*)vcall<s32>(current, 0x14, size, alignment);
}
