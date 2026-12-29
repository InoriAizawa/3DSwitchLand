#include "Library/Cfl/CflResult.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Math/Vector.hpp"
#include "System/HiddenMiiReaderDestructor.hpp"
#include "Types.hpp"

void al::LinearRailPart::set(const sead::Vector3f& start, const sead::Vector3f& end)
{
    f32 y;
    f32 z;
    mStart.x = start.x;
    mStart.y = start.y;
    mStart.z = start.z;
    mStartToEnd.setSub(end, start);
    f32 x5 = mStartToEnd.x;
    y = mStartToEnd.y;
    z = mStartToEnd.z;
    mLength = __builtin_sqrtf(x5 * x5 + y * y + z * z);
}

al::LinearRailPart::LinearRailPart()
{
    mStart = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mStartToEnd.z = sead::Vector3f::zero.z;
    mStartToEnd.x = x;
    mStartToEnd.y = y;
    mLength = 0.0f;
}

void HiddenMiiReader::open()
{
    if (cfl::openHiddenDatabase(mBuffer) == cCflResult_Success) mIsOpen = true;
}
