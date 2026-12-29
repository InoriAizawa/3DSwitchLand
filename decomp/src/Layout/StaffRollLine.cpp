#include "Layout/StaffRollLine.hpp"

#include "Layout/StaffRollLineKind.hpp"
#include "Types.hpp"

StaffRollShownLine::StaffRollShownLine()
{
    mLayout = NULL;
    mLine = -1;
}

StaffRollLineInfo::StaffRollLineInfo()
{
    mKind = (StaffRollLineKind)0;
    mPrevJobNum = 0;
    mPrevNameNum = 0;
    mPrevBlankNum = 0;
}
