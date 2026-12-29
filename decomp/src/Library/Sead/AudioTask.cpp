#include "Library/Sead/TickTime.hpp"

#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Sead/AudioInitializerBase.hpp"
#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/AudioMgrDisposer.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Library/Sead/AudioStopper.hpp"
#include "Library/Sead/AudioStopperCtrTypes.hpp"
#include "Library/Sead/AudioSystemArg.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/AudioTask.hpp"
#include "Library/Sead/CalculateTaskTypes.hpp"
#include "Library/Sead/ProcessMeter.hpp"
#include "Library/Sead/ProcessMeterAttach.hpp"
#include "Library/Sead/ProcessMeterSection.hpp"
#include "Library/Sead/TaskParameter.hpp"
#include "Library/Sead/TickSpan.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RootTask.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003DA394[];
extern u8 data_003DA950[];
extern u8 data_003DA960[];

void sead::ProcessMeterBarBase::measureEnd(const sead::TickTime& time)
{
    sead::TickSpan span;
    s32 endTime[2];
    sead::TickSpan elapsed;
    (*(sead::TickTime*)endTime) = time;
    s32 bufferIndex = mBufferIndex;
    mLastEndTimes[safeIndex(bufferIndex, 2)] = (*(sead::TickTime*)endTime);
    s32 overflowNum = mOverflowNum;
    if (overflowNum > 0) {
        mOverflowNum = overflowNum - 1;
    } else {
        s32 bufferIndex2 = mBufferIndex;
        s32 currentSection = mCurrentSection;
        sead::ProcessMeterSectionBuffer* processMeterSectionBuffer = &mSectionBuffers[safeIndex(bufferIndex2, 2)];
        sead::ProcessMeterSection* section = (u32)processMeterSectionBuffer->mSize > (u32)currentSection ? &processMeterSectionBuffer->mBuffer[currentSection] : NULL;
        s32 tickHigh = section->mBeginTime.mTickHigh;
        ::calcTickSpan(&elapsed, tickHigh, ((sead::TickTime*)endTime)->mTickLow, ((sead::TickTime*)endTime)->mTickHigh, section->mBeginTime.mTickLow, tickHigh);
        sead::ProcessMeterSectionBuffer* processMeterSectionBuffer2 = &mSectionBuffers[0];
        if (elapsed.mSpanHigh < 0) (*(sead::TickTime*)endTime) = section->mBeginTime;
        s32 bufferIndex3 = mBufferIndex;
        s32 currentSection2 = mCurrentSection;
        if ((u32)bufferIndex3 < 2) processMeterSectionBuffer2 = &processMeterSectionBuffer2[bufferIndex3];
        sead::ProcessMeterSection* endedSection = (u32)processMeterSectionBuffer2->mSize > (u32)currentSection2 ? &processMeterSectionBuffer2->mBuffer[currentSection2] : NULL;
        sead::calcTickSpan(&span, (*(sead::TickTime*)endTime), endedSection->mBeginTime.mTickLow, endedSection->mBeginTime.mTickHigh);
        endedSection->mSpan = span;
        s32 bufferIndex4 = mBufferIndex;
        s32 currentSection3 = mCurrentSection;
        sead::ProcessMeterSectionBuffer* processMeterSectionBuffer3 = &mSectionBuffers[safeIndex(bufferIndex4, 2)];
        mCurrentSection = ((u32)processMeterSectionBuffer3->mSize > (u32)currentSection3 ? &processMeterSectionBuffer3->mBuffer[currentSection3] : NULL)->mParentIndex;
    }
}

void sead::ProcessMeterBarBase::measureEnd()
{
    sead::TickTime tickTime;
    measureEnd(tickTime);
}

void sead::ProcessMeterBarBase::measureBegin()
{
    sead::Color4f barColor;
    sead::TickTime tickTime;
    barColor = mColor;
    measureBegin(tickTime, barColor);
}

void sead::ProcessMeterBarBase::measureBegin(const sead::TickTime& time, const sead::Color4f& color)
{
    f32 r = color.r;
    f32 g = color.g;
    f32 b = color.b;
    f32 a = color.a;
    s32 bufferIndex = mBufferIndex;
    f32 currentSection = flt(mCurrentSection);
    s32* sectionNum = &mSectionNums[safeIndex(bufferIndex, 2)];
    if (*sectionNum >= mSectionBuffers[0].mSize) {
        mOverflowNum++;
        return;
    }
    s32 sectionIndex = mSectionNums[safeIndex(bufferIndex, 2)];
    sead::ProcessMeterSectionBuffer* sectionBuffer = &mSectionBuffers[safeIndex(bufferIndex, 2)];
    sead::ProcessMeterSection* section = (sead::ProcessMeterSection*)sectionBuffer->mSize;
    sead::ProcessMeterSection* bufferSize = section;
    if ((u32)(s32)bufferSize > (u32)sectionIndex) section = &sectionBuffer->mBuffer[sectionIndex];
    u32 tickLow = time.mTickLow;
    s32 tickHigh = time.mTickHigh;
    if ((u32)(s32)bufferSize <= (u32)sectionIndex) section = NULL;
    section->mBeginTime.mTickLow = tickLow;
    section->mBeginTime.mTickHigh = tickHigh;
    section->mSpan.mSpanLow = -1;
    section->mSpan.mSpanHigh = -1;
    section->mColor.a = a;
    (f32&)section->mParentIndex = currentSection;
    section->mColor.r = r;
    section->mColor.g = g;
    section->mColor.b = b;
    s32 bufferIndex2 = mBufferIndex;
    mCurrentSection = mSectionNums[safeIndex(bufferIndex2, 2)];
    s32* sectionNumToRaise = &mSectionNums[safeIndex(bufferIndex2, 2)];
    (*sectionNumToRaise)++;
}

sead::AudioMgr* sead::AudioMgr::createInstance(sead::Heap* heap)
{
    if (!sAudioMgrInstance) {
        void* audioMgr = allocFromHeap(0x3C, heap, 4);
        sead::IDisposer* disposer = (sead::IDisposer*)((u8*)audioMgr + 0x4);
        if (disposer) {
            new (disposer) sead::IDisposer();
            field<s32>(disposer, 0x0) = (s32)data_003DA950;
        }
        sAudioMgrDisposer = (sead::AudioMgrDisposer*)disposer;
        if (audioMgr) {
            field<s32>(audioMgr, 0x0) = (s32)data_003DA960;
            field<s32>(audioMgr, 0x14) = 0;
            field<s32>(audioMgr, 0x18) = 0;
            field<s32>(audioMgr, 0x1C) = 0;
            field<s32>(audioMgr, 0x20) = 0;
            field<s32>(audioMgr, 0x28) = (s32)((u8*)audioMgr + 0x24);
            field<s32>(audioMgr, 0x2C) = 0;
            field<s32>(audioMgr, 0x24) = (s32)((u8*)audioMgr + 0x24);
            field<s32>(audioMgr, 0x34) = 0;
            field<u8>(audioMgr, 0x38) = 0;
            field<s32>(audioMgr, 0x30) = 4;
        }
        sAudioMgrInstance = (sead::AudioMgr*)audioMgr;
    }
    return sAudioMgrInstance;
}

void sead::AudioMgr::calc()
{
    if (mIsInitialized) {
        sead::AudioPlayerBase* audioPlayer = mAudioPlayer;
        if (audioPlayer) vcall<void>(audioPlayer, 0xC);
        sead::AudioStopper* audioStopper = mAudioStopper;
        if (audioStopper) vcall<void>(audioStopper, 0xC);
        if (mModuleNum != 0) {
            sead::ListNode* next = mModuleList.mNext;
            s32 moduleListOffset = mModuleListOffset;
            for (;;) {
                s32 module = (s32)((u8*)next + -moduleListOffset);
                if (module == (s32)((u8*)this + -mModuleListOffset + 0x24)) break;
                vcall<void>(module, 0x14);
                next = (sead::ListNode*)field<s32>(module, moduleListOffset + 0x4);
            }
        }
    }
}

void sead::AudioMgr::initialize(sead::AudioSystemArg* arg, sead::Heap* heap)
{
    s32 moduleListOffset;
    if (heap) {
        mHeap = heap;
    } else {
        mHeap = sead::Heap::getCurrent();
    }
    if (arg) {
        mAudioSystem = arg->mAudioSystem;
        mAudioStopper = arg->mAudioStopper;
        mAudioPlayer = arg->mAudioPlayer;
        mInitializer = arg->mInitializer;
        while (arg->mModuleNum != 0) {
            sead::ListNode* listNode = sead::popFrontListNode((sead::ListImpl*)&arg->mModuleList);
            sead::ListNode* listNode2 = listNode;
            if (listNode2) moduleListOffset = arg->mModuleListOffset;
            if (listNode2) listNode = (sead::ListNode*)((u8*)listNode + -moduleListOffset);
            mModuleList.insertFront((sead::ListNode*)((u8*)listNode + mModuleListOffset));
            mModuleNum++;
        }
    }
    if (!mAudioSystem) {
        void* newSystem = newFromHeap(0x4C, heap, 4);
        if (newSystem) new (newSystem) sead::AudioSystemCtr();
        mAudioSystem = (sead::AudioSystemCtr*)newSystem;
    }
    if (!mAudioPlayer) {
        void* newPlayer = newFromHeap(0xC0, heap, 4);
        if (newPlayer) new (newPlayer) sead::AudioPlayer();
        mAudioPlayer = (sead::AudioPlayerBase*)newPlayer;
    }
    if (!mAudioStopper) {
        void* newStopper = newFromHeap(16, heap, 4);
        if (newStopper) new (newStopper) sead::AudioStopperCtr();
        mAudioStopper = (sead::AudioStopper*)newStopper;
    }
    sead::AudioSystemCtr* audioSystem = mAudioSystem;
    if (audioSystem) audioSystem->initialize();
    sead::AudioPlayerBase* audioPlayer = mAudioPlayer;
    if (audioPlayer) audioPlayer->initialize();
    sead::AudioStopper* audioStopper = mAudioStopper;
    if (audioStopper) vcall<void>(audioStopper, 0x8, (s32)this);
    sead::AudioInitializer* initializer = mInitializer;
    if (initializer) initializer->loadSoundArchive(this);
    if (mModuleNum != 0) {
        sead::ListNode* next = mModuleList.mNext;
        s32 moduleListOffset2 = mModuleListOffset;
        for (;;) {
            s32 module = (s32)((u8*)next + -moduleListOffset2);
            if (module == (s32)((u8*)this + -mModuleListOffset + 0x24)) break;
            vcall<void>(module, 0xC, (s32)this, (s32)heap);
            next = (sead::ListNode*)field<s32>(module, moduleListOffset2 + 0x4);
        }
    }
    sead::AudioInitializer* initializer2 = mInitializer;
    if (initializer2) initializer2->setupPlayer();
    mIsInitialized = true;
}

sead::ListNode* sead::popFrontListNode(sead::ListImpl* list)
{
    sead::ListNode* next;
    if (list->mCount <= 0) {
        next = NULL;
    } else {
        next = list->mStartEnd.mNext;
        sead::ListNode* prev = next->mPrev;
        if (prev) prev->mNext = next->mNext;
        sead::ListNode* next2 = next->mNext;
        if (next2) next2->mPrev = next->mPrev;
        next->mNext = NULL;
        next->mPrev = NULL;
        list->mCount--;
    }
    return next;
}

void sead::AudioTask::calc()
{
    if (sProcessMeter) mProcessMeterBar->measureBegin();
    sead::AudioMgr* sAudioMgrInstance2 = sAudioMgrInstance;
    if (sAudioMgrInstance2) sAudioMgrInstance2->calc();
    if (!sProcessMeter) return;
    mProcessMeterBar->measureEnd();
}

void sead::AudioTask::exit()
{
    sead::AudioMgr* sAudioMgrInstance2 = sAudioMgrInstance;
    if (!sAudioMgrInstance2) return;
    sAudioMgrInstance2->finalize();
}

void sead::AudioTask::enter()
{
    sead::ProcessMeter* sProcessMeter2 = sProcessMeter;
    if (!sProcessMeter2) return;
    sProcessMeter2->attachProcessMeterBar(mProcessMeterBar);
}

void sead::AudioTask::prepare()
{
    sead::Heap* heap = sead::Heap::getCurrent();
    sead::TaskParameter* parameter = mParameter;
    sead::AudioSystemArg* audioSystemArg = sead::DynamicCast<sead::AudioSystemArg>(parameter);
    sead::AudioMgr::createInstance(heap)->initialize(audioSystemArg, heap);
}

sead::AudioTask::AudioTask(sead::TaskConstructArg* arg)
    : sead::CalculateTask(*arg, "AudioTask")
{
    mIsInstance = false;
    mProcessMeterBar = NULL;
    void* meterBar = operator new(0xC0);
    if (meterBar) {
        new (meterBar) sead::ProcessMeterBarBase((sead::ProcessMeterSection*)((u8*)meterBar + 0x70), 1, "audio", cDefaultClearColor);
        field<s32>(meterBar, 0x0) = (s32)data_003DA394;
        constructArray((u8*)meterBar + 0x70, (void*)&construct<sead::ProcessMeterSection>, 0x28, 2);
    }
    mProcessMeterBar = (sead::ProcessMeterBarBase*)meterBar;
}

sead::AudioTask::~AudioTask()
{
    sead::ProcessMeterBarBase* processMeterBar = mProcessMeterBar;
    if (processMeterBar) {
        delete processMeterBar;
        mProcessMeterBar = NULL;
    }
    if (mIsInstance) sAudioTask = NULL;
}

void sead::calcTickSpan(sead::TickSpan* span, const sead::TickTime& end, u32 beginLow, s32 beginHigh)
{
    u32 tickLow = end.mTickLow;
    s32 spanHigh = end.mTickHigh - beginHigh - ((tickLow >= beginLow) ^ 1);
    span->mSpanLow = tickLow - beginLow;
    span->mSpanHigh = spanHigh;
}

void sead::ProcessMeterBarBase::setProcessMeter(sead::ProcessMeter* processMeter)
{
    mProcessMeter = processMeter;
}
