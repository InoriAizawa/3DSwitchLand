#include "Library/Model/AnimPlayerBase.hpp"

#include "Types.hpp"

al::AnimPlayerBase::AnimPlayerBase()
{
    mResourceTable = NULL;
    mIsUpdated = false;
    mIsPlaying = false;
}
