#include "Library/Audio/BgmLineStop.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineInfo.hpp"
#include "Library/Audio/BgmLineLabel.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmLineNrvStop.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void al::BgmLine::stop(s32 fadeFrames, bool isWaitStop)
{
    mKind = NULL;
    mPlayer->stop(fadeFrames);
    if (!isWaitStop) return;
    mStopFrames = fadeFrames;
    mNextKind = NULL;
    al::setNerve((al::LiveActor*)this, &sBgmLineNrvStop);
}

void al::BgmLineDirector::startStarLine(const char* kind)
{
    mStarLine->mIsActive = true;
    mStageLine->pause(5);
    mNoteObjLine->pause(5);
    mMiniGameLine->pause(5);
    mStageLine->setStartFromFirstBeat(false);
    mFanfareLine->stop(0, false);
    mFanfareLine->mIsActive = false;
    mStarLine->start(kind);
}

bool al::BgmLine::start(const char* kind)
{
    bool isActive = mIsActive;
    if (isActive) {
        mKind = NULL;
        mStopFrames = 0;
        mStartDelay = 0;
        mNextKind = NULL;
        mPlayer->stop(0);
        mKind = kind;
        s32 i = 0;
        if (mInfo->mLabelNum != 0) {
            while (!al::isEqualString(mInfo->mLabels[i].mKind, kind)) {
                i++;
                if ((u32)mInfo->mLabelNum <= (u32)i) return false;
            }
            const char* label = mInfo->mLabels[i].mLabel;
            if (label) {
                isActive = mPlayer->start(label, 0);
                return isActive;
            }
        }
        return false;
    }
    return isActive;
}
