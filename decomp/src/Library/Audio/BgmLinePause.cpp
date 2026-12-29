#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Types.hpp"

void al::BgmLineDirector::pause(s32 fadeFrames)
{
    if (!findPlayingLine()) return;
    findPlayingLine()->pause(fadeFrames);
}

void al::BgmLineDirector::resume(s32 fadeFrames)
{
    if (!findPlayingLine()) return;
    findPlayingLine()->resume(fadeFrames);
}
