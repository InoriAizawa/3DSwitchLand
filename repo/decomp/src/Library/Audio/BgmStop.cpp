#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Types.hpp"

void al::BgmDirector::stopBgm(s32 fadeFrames)
{
    mLineDirector->stopAll(fadeFrames);
}
