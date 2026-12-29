#include "Library/Audio/BgmBeatCounter.hpp"
#include "Library/Audio/BgmBeatCounterUpdate.hpp"

al::BgmBeatCounter::BgmBeatCounter(al::BgmPlayParam** playParam)
{
    mSample = -1;
    mPlayParam = playParam;
    mPrevSample = -1;
}
