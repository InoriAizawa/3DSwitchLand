#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"

void al::BgmLineDirector::updateBeat()
{
    mStageLine->mPlayer->updateBeat();
}
