#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"

#include "MapObj/CollapseMapParts.hpp"

const char* al::ActionAnimCtrl::getPlayingActionName()
{
    al::ActionAnimInfo* currentInfo = mCurrentInfo;
    if (currentInfo) currentInfo = (al::ActionAnimInfo*)currentInfo->mActionName;
    return (const char*)currentInfo;
}
