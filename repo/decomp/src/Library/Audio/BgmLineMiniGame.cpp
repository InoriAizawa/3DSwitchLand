#include "Library/Audio/BgmLineMiniGame.hpp"

#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void al::BgmDirector::stopMiniGameLine(s32 fadeFrames)
{
    mLineDirector->stopMiniGameLine(fadeFrames);
}

void al::BgmLineDirector::stopMiniGameLine(s32 fadeFrames)
{
    mMiniGameLine->stop(fadeFrames, false);
    mMiniGameLine->mIsActive = false;
}

void al::BgmLineDirector::endHurryUp()
{
    if (!mIsKeepHurryUp) {
        mStageLine->setTempoMode(0);
        mMiniGameLine->setTempoMode(0);
        mStarLine->setTempoMode(0);
        mFanfareLine->setTempoMode(0);
    }
    const char* kind = mFanfareLine->mKind;
    if (kind && al::isEqualString(kind, "HurryUp")) {
        mStageLine->setStartFromFirstBeat(false);
        mFanfareLine->stop(5, false);
        mFanfareLine->mIsActive = false;
    }
}

void al::BgmLineDirector::setTempoMode(s32 mode)
{
    if (mIsKeepHurryUp && mode != 2) return;
    mStageLine->setTempoMode(mode);
    mMiniGameLine->setTempoMode(mode);
    mStarLine->setTempoMode(mode);
    mFanfareLine->setTempoMode(mode);
}

bool al::BgmDirector::isPlayingStarBgm()
{
    return mLineDirector->mStarLine->mIsActive;
}

void al::BgmLineDirector::startFanfareLine(const char* kind)
{
    mFanfareLine->mIsActive = true;
    mStageLine->pause(3);
    mMiniGameLine->pause(3);
    mStarLine->pause(3);
    mFanfareLine->stop(0, false);
    mFanfareLine->start(kind);
}

void al::BgmLineDirector::changeToNoteObjLine()
{
    mStageLine->pause(0x1E);
    mMiniGameLine->pause(0x1E);
    mStarLine->pause(0x1E);
    mNoteObjLine->mIsActive = true;
}
