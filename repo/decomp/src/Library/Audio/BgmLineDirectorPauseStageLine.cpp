#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Types.hpp"

void al::BgmLineDirector::pauseStageLine(s32 fadeFrames)
{
    mStageLine->pause(fadeFrames);
}
