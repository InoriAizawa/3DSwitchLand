#include "Library/Action/ActionAnimDataInfo.hpp"

#include "Library/Action/ActionAnimDataInfoTypes.hpp"
#include "Types.hpp"

al::ActionAnimDataInfo::ActionAnimDataInfo()
{
    mName = NULL;
    mFrame = -1.0f;
    mIsKeepAnim = false;
    mIsActionAnim = false;
}
