#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Types.hpp"

void al::BgmLineDirector::stopStarLine(s32 fadeFrames)
{
    mStarLine->stop(fadeFrames, false);
    mStarLine->mIsActive = false;
}
