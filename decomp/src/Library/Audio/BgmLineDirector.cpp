#include "Library/Audio/BgmLineDirector.hpp"
#include "Types.hpp"

al::BgmLineDirector::BgmLineDirector()
{
    mStageLine = NULL;
    mMiniGameLine = NULL;
    mStarLine = NULL;
    mFanfareLine = NULL;
    mNoteObjLine = NULL;
    mStageBgmInfo = NULL;
    mPlayParamList = NULL;
    mChangeAreaChecker = NULL;
    mIsUpdateChangeArea = false;
    mIsKeepHurryUp = false;
}
