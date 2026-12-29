#include "Save/GameDataCommonWrite.hpp"

#include "Library/Sead/Stream.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Types.hpp"

void GameDataCommon::write(sead::Stream* stream)
{
    stream->writeMemBlock(mFlags, 4);
    mMetMiiList->write(stream);
    CourseRecordTable* courseRecords = mCourseRecords;
    s32 courseNum = courseRecords->mCourseNum;
    stream->writeMemBlock(courseRecords->mMiis, courseNum * 0x60);
    stream->writeMemBlock(courseRecords->mTimes, courseRecords->mCourseNum << 1);
    stream->writeMemBlock((void*)mReserved, 32);
}
