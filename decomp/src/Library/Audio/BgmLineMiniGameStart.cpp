#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void al::BgmLineDirector::startMiniGameLine(const char* kind, s32 delay)
{
    if (mIsKeepHurryUp) {
        mStageLine->setTempoMode(2);
        mMiniGameLine->setTempoMode(2);
        mStarLine->setTempoMode(2);
        mFanfareLine->setTempoMode(2);
    }
    mMiniGameLine->mIsActive = true;
    mStageLine->pause(0xA);
    mStarLine->pause(0xA);
    mNoteObjLine->pause(0xA);
    mStageLine->setStartFromFirstBeat(false);
    mFanfareLine->stop(0, false);
    mFanfareLine->mIsActive = false;
    al::BgmLine* miniGameLine = mMiniGameLine;
    if (delay == 0) {
        miniGameLine->start(kind);
        return;
    }
    miniGameLine->startDelayed(kind, delay);
}
