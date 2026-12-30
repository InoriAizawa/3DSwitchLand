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
