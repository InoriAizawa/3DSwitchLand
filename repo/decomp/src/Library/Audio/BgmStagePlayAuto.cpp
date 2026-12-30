#include "Library/Audio/BgmStagePlayAuto.hpp"

#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "Types.hpp"

void al::BgmLineDirector::startStageLineAuto(const char* kind)
{
    if (mStageBgmInfo->mIsNoPlayStageAuto) return;
    startStageLine(kind);
}

s32 al::BgmDirector::getPlayingKeyNumber()
{
    al::BgmLineDirector* lineDirector = mLineDirector;
    al::BgmLine* bgmLine = lineDirector->findPlayingLine();
    if (!bgmLine) return (s32)bgmLine;
    return lineDirector->findPlayingLine()->getKeyNumber();
}

bool al::BgmDirector::isBeat(s32 beat)
{
    al::BgmLine* stageLine = mLineDirector->mStageLine;
    if (stageLine) {
        if (stageLine->mIsActive) return stageLine->isBeat(beat);
        stageLine = NULL;
    }
    return (s32)stageLine;
}
