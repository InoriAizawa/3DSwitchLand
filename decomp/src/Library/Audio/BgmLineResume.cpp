#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Types.hpp"

void al::BgmLine::resume(s32 fadeFrames)
{
    mPauseCtrl->resume(1, fadeFrames);
}

al::BgmLine* al::BgmLineDirector::findPlayingLine()
{
    al::BgmLine* line = mFanfareLine;
    if (!line->mIsActive) {
        line = mNoteObjLine;
        if (!line->mIsActive) {
            line = mStarLine;
            if (!line->mIsActive) {
                line = mMiniGameLine;
                if (!line->mIsActive) {
                    al::BgmLine* stageLine = mStageLine;
                    if (!stageLine->mIsActive) stageLine = NULL;
                    return stageLine;
                }
            }
        }
    }
    return line;
}

// Whether the next start skips what comes before the first beat.
void al::BgmLine::setStartFromFirstBeat(bool isStartFromFirstBeat)
{
    mPlayer->mIsStartFromFirstBeat = isStartFromFirstBeat;
}
