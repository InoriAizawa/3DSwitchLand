#include "Library/Audio/BgmBeatCounterUpdate.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Types.hpp"

s32 al::BgmLine::getKeyNumber()
{
    al::BgmPlayParam* playParam = mPlayer->mPlayParam;
    if (playParam) playParam = (al::BgmPlayParam*)playParam->mKeyNumber;
    return (s32)playParam;
}
