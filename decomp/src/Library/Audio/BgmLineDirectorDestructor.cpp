#include "Library/Audio/BgmLineDirectorDestructor.hpp"

#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"

al::BgmLineDirector::~BgmLineDirector()
{
    mStageLine->stop(0, false);
    mMiniGameLine->stop(0, false);
    mMiniGameLine->mIsActive = false;
    mStarLine->stop(0, false);
    mStarLine->mIsActive = false;
    mStageLine->setStartFromFirstBeat(false);
    mFanfareLine->stop(0, false);
    mFanfareLine->mIsActive = false;
    mNoteObjLine->stop(0, false);
    mNoteObjLine->mIsActive = false;
}
