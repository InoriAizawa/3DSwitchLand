#include "Library/Sead/DateTimeUnixTime.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/ExpHeap.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/HeapMgr.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/HeapMgrDisposer.hpp"
#include "Library/Sead/MessageQueue.hpp"
#include "Library/Sead/ThreadMgrParts.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

extern u8 data_003DA924[];
extern u8 data_003DA940[];
extern bool sIsArenaInitialized;

void sead::DateTime::setUnixTime(const s32& year, const s32& month, const s32& day, const s32& hour, const s32& minute, const s32& second)
{
    s32 date[4];
    s32 time[3];
    bool isLeapYear;
    s32 dateYear;
    new (date) nn::fnd::Date((s32*)&year, (s32*)&month, (s32*)&day);
    new (time) nn::fnd::TimeOfDay((s32*)&hour, (s32*)&minute, (s32*)&second);
    s32 dateMonth = field<s32>(date, 0x4);
    s32 dayOfYear = cDaysBeforeMonth[dateMonth] + field<s32>(date, 0x8) - 1;
    if ((u32)dateMonth > 2 && nn::fnd::isLeapYear(field<s32>(date, 0x0))) dayOfYear++;
    s32 leapYear = 0x7B2;
    s32 dayNum = field<s32>(date, 0x0) * 0x16D + dayOfYear - 0xAF8CA;
    if ((u32)field<s32>(date, 0x0) > (u32)leapYear) {
        do {
            isLeapYear = nn::fnd::isLeapYear(leapYear);
            dateYear = field<s32>(date, 0x0);
            if (isLeapYear) dayNum++;
            leapYear++;
        } while ((u32)dateYear > (u32)leapYear);
    }
    s32 secondOfDay = field<s32>(time, 0x8) + ((field<s32>(time, 0x4) + (field<s32>(time, 0x0) * 0xF << 2)) * 0xF << 2);
    field<s32>(this, 0x0) = secondOfDay + dayNum * 0x15180;
    field<s32>(this, 0x4) = ((u32)(secondOfDay + dayNum * 0x15180) < (u32)(dayNum * 0x15180));
}

void nn::fnd::DateTime::getNow(nn::fnd::DateTime* now)
{
    s64 q1;
    q1 = nn::os::getSystemTimeInMilliseconds();
    s64 millisecondsLow = (s32)q1;
    s32 millisecondsHigh = (s32)(q1 >> 32);
    s32 nanosecondsLow = (s32)((s64)((u64)(u32)0xF4240 * (u32)millisecondsLow));
    s32 nanosecondsHigh = millisecondsHigh * 0xF4240 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)millisecondsLow)) >> 32);
    u32 sSystemTimeOffsetLow2 = sSystemTimeOffsetLow;
    s32 milliseconds = (s32)(join(nanosecondsLow, nanosecondsHigh) / join(0xF4240, 0));
    s32 nowHigh = (s32)((join(nanosecondsLow, nanosecondsHigh) / join(0xF4240, 0)) >> 32) + sSystemTimeOffsetHigh + ((u32)(milliseconds + sSystemTimeOffsetLow2) < (u32)sSystemTimeOffsetLow2);
    field<s32>(now, 0x0) = milliseconds + sSystemTimeOffsetLow2;
    field<s32>(now, 0x4) = nowHigh;
}

void* nn::os::ThreadLocalStorage::getValue()
{
    s32 slot = mSlot;
    return (lsr(sTlsSlotUsedBits, slot) & 1) == 0 ? NULL : (void*)field<s32>(tls(), slot * 4);
}

void sead::Arena::initializeImpl_()
{
    s32 heapNum;
    sead::Arena* arena = sArena;
    sead::ExpHeap* expHeap = sead::ExpHeap::create(arena->mStart, arena->mSize, "RootHeap", false);
    s32 heapIndex = sRootHeapNum;
    if (heapIndex >= sMaxRootHeapNum) {
        heapNum = sRootHeapNum;
    } else {
        sRootHeaps[heapIndex] = (sead::Heap*)expHeap;
        heapNum = sRootHeapNum + 1;
        sRootHeapNum = heapNum;
    }
    sead::Heap* rootHeap = heapNum != 0 ? *sRootHeaps : NULL;
    if (!sHeapMgr) {
        void* p = allocFromHeap(0x18, rootHeap, 4);
        sead::IDisposer* disposer = (sead::IDisposer*)((u8*)p + 0x4);
        if (disposer) {
            new (disposer) sead::IDisposer();
            field<s32>(disposer, 0x0) = (s32)data_003DA924;
        }
        sHeapMgrDisposer = (sead::HeapMgrDisposer*)disposer;
        if (p) {
            field<s32>(p, 0x0) = (s32)data_003DA940;
            field<s32>(p, 0x14) = 0;
        }
        sHeapMgr = (sead::HeapMgr*)p;
    }
    sIsArenaInitialized = true;
}
