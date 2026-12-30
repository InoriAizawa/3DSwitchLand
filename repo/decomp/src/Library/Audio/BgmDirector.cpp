#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::BgmDirector::BgmDirector(bool isMute)
{
    mIsMute = isMute;
    mLineDirector = NULL;
    mIsPaused = false;
    mIsBeatStage = false;
    mVolumeKind = 0;
    mLineDirector = new al::BgmLineDirector();
    initNerve(&sBgmDirectorNrvPlay, 0);
}
