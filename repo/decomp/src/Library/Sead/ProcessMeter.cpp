#include "Library/Sead/ProcessMeter.hpp"

#include "Library/Eft/EditorCamera.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Sead/ProcessMeterAttach.hpp"
#include "Library/Sead/ProcessMeterSection.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::ProcessMeterBarBase::~ProcessMeterBarBase()
{
    sead::ProcessMeter* processMeter = mProcessMeter;
    if (processMeter) processMeter->detachProcessMeterBar(this);
}

void sead::ProcessMeter::detachProcessMeterBar(sead::ProcessMeterBarBase* bar)
{
    ((sead::ListNode*)((u8*)bar + mBarNodeOffset))->erase();
    mBars.mCount--;
    bar->setProcessMeter(NULL);
}

sead::ProcessMeterSection::ProcessMeterSection()
{
    mSpan.mSpanLow = 0;
    mSpan.mSpanHigh = 0;
    mColor.r = cColorElementMin;
    mColor.g = cColorElementMin;
    mColor.b = cColorElementMin;
    mColor.a = cColorElementMax;
}

sead::ProcessMeterBarBase::ProcessMeterBarBase(sead::ProcessMeterSection* sections, s32 sectionNum, const sead::SafeString& name, const sead::Color4f& color)
{
    const char* stringTop = name.mStringTop;
    mName.mStringTop = stringTop;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mProcessMeter = NULL;
    mColor = color;
    mBufferIndex = 0;
    mCurrentSection = -1;
    mOverflowNum = 0;
    if (sectionNum > 0 && sections) {
        mSectionBuffers[0].mSize = sectionNum;
        mSectionBuffers[0].mBuffer = sections;
    }
    sead::ProcessMeterSection* secondBuffer = &sections[sectionNum];
    mSectionNums[0] = 0;
    if (sectionNum > 0 && secondBuffer) {
        mSectionBuffers[1].mBuffer = secondBuffer;
        mSectionBuffers[1].mSize = sectionNum;
    }
    mSectionNums[1] = 0;
}
