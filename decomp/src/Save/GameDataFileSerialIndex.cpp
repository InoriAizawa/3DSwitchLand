#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Types.hpp"

s32 GameDataFile::calcSerialIndex(s32 worldIndex, s32 courseIndex)
{
    return mCourseList->calcSerialIndex(worldIndex, courseIndex);
}
