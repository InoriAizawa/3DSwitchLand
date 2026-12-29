#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Camera/CameraSwitcherEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__BgmLineNrvStartAfterStop.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "System/Application.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern const char* data_003EF5F8;

s32 al::BgmChangeAreaChecker::getPrevKindIndex()
{
    al::AreaObj* prevArea = mPrevArea;
    if (!prevArea) return -1;
    return al::getAreaObjArg0(prevArea);
}

bool al::BgmChangeAreaChecker::isPrevArea()
{
    s32 prevArea = (s32)mPrevArea;
    if (prevArea != 0) {
        al::getAreaObjArg4((al::AreaObj*)prevArea);
        al::getAreaObjArg5(mPrevArea);
        al::getAreaObjArg6(mPrevArea);
        al::getAreaObjArg7(mPrevArea);
        prevArea = 1;
    }
    return prevArea;
}

s32 al::BgmChangeAreaChecker::getPrevFadeFrames()
{
    al::AreaObj* prevArea = mPrevArea;
    if (!prevArea) return -1;
    return al::getAreaObjArg1(prevArea);
}

s32 al::BgmChangeAreaChecker::getKindIndex()
{
    al::AreaObj* area = mArea;
    if (!area) return -1;
    return al::getAreaObjArg0(area);
}

s32 al::BgmChangeAreaChecker::getFadeFrames()
{
    al::AreaObj* area = mArea;
    if (!area) return -1;
    return al::getAreaObjArg1(area);
}

al::BgmTrackState* al::BgmChangeAreaChecker::getTrackState()
{
    al::AreaObj* area = mArea;
    if (!area) {
        mTrackState->mTracks[0] = -1;
        mTrackState->mTracks[1] = -1;
        mTrackState->mTracks[2] = -1;
        mTrackState->mTracks[3] = -1;
        return mTrackState;
    }
    mTrackState->mTracks[0] = al::getAreaObjArg4(area);
    mTrackState->mTracks[1] = al::getAreaObjArg5(mArea);
    mTrackState->mTracks[2] = al::getAreaObjArg6(mArea);
    mTrackState->mTracks[3] = al::getAreaObjArg7(mArea);
    return mTrackState;
}

void al::BgmChangeAreaChecker::update()
{
    sead::Vector3f playerTrans;
    sead::Vector3f* vector3f = &rp::tryGetPlayerTrans((al::LiveActor*)this);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    playerTrans.z = vector3f->z;
    playerTrans.x = x;
    playerTrans.y = y;
    mPrevArea = mArea;
    al::AreaObj* areaObj = al::findAreaObj("BgmChangeArea", playerTrans);
    mArea = areaObj;
    if (areaObj && al::getAreaObjArg3(areaObj) > 0) mArea->mIsValid = false;
    al::AreaObj* prevArea = mPrevArea;
    mIsChanged = prevArea != mArea ? 1 : 0;
    if (prevArea && al::getAreaObjArg3(prevArea) > 0) mIsChanged = false;
}

void al::BgmLineDirector::updateChangeArea()
{
    al::BgmTrackState defaultTrackState;
    mChangeAreaChecker->update();
    if (mChangeAreaChecker->mIsChanged) {
        al::BgmChangeAreaChecker* changeAreaChecker = mChangeAreaChecker;
        if (!changeAreaChecker->mArea) {
            s32 prevFadeFrames_ = changeAreaChecker->getPrevFadeFrames();
            if (mChangeAreaChecker->getPrevKindIndex() < 0) {
                if (prevFadeFrames_ < 0) goto L70;
            } else {
                if (prevFadeFrames_ > 0) {
                    const char* defaultKind = data_003EF5F8;
                    al::BgmLine* stageLine = mStageLine;
                    if (!mStarLine->mIsActive) {
                        stageLine->startAfterStop(defaultKind, prevFadeFrames_);
                        goto L70;
                    }
                    stageLine->start(defaultKind);
                    mStageLine->pause(0);
                    goto L70;
                }
                mStageLine->stop(0, false);
            }
            startStageLine(data_003EF5F8);
        L70:;
            if (mChangeAreaChecker->isPrevArea()) {
                defaultTrackState.mTracks[0] = 1;
                defaultTrackState.mTracks[1] = 0;
                defaultTrackState.mTracks[2] = 0;
                defaultTrackState.mTracks[3] = 0;
                mStageLine->changeTracks(defaultTrackState, 0xF);
            }
        } else {
            s32 kindIndex_ = changeAreaChecker->getKindIndex();
            s32 fadeFrames = mChangeAreaChecker->getFadeFrames();
            if (kindIndex_ == -1) {
                if (fadeFrames >= 0) mStageLine->stop(fadeFrames, false);
            } else if (fadeFrames <= 0) {
                mStageLine->stop(0, false);
                startStageLine(mStageBgmInfo->findKind(kindIndex_));
            } else {
                const char* kind = mStageBgmInfo->findKind(kindIndex_);
                al::BgmLine* stageLine2 = mStageLine;
                if (!mStarLine->mIsActive) {
                    stageLine2->startAfterStop(kind, fadeFrames);
                } else {
                    stageLine2->start(kind);
                    mStageLine->pause(0);
                }
            }
            al::BgmTrackState* areaTrackState = mChangeAreaChecker->getTrackState();
            if (areaTrackState) mStageLine->changeTracks(*areaTrackState, 0xF);
        }
    }
}

void al::BgmLineDirector::updateLines()
{
    al::BgmLine* stageLine = mStageLine;
    stageLine->update();
    al::BgmLine* miniGameLine = mMiniGameLine;
    miniGameLine->update();
    al::BgmLine* starLine = mStarLine;
    starLine->update();
    al::BgmLineFanfare* fanfareLine = mFanfareLine;
    fanfareLine->update();
    al::BgmLineNoteObj* noteObjLine = mNoteObjLine;
    noteObjLine->update();
    if (mIsUpdateChangeArea) updateChangeArea();
    updateNerve();
    if (mFanfareLine->mIsJustEnded) {
        al::BgmLine* bgmLine = findPlayingLine();
        if (bgmLine) bgmLine->resume(5);
    }
    if (mNoteObjLine->mIsJustEnded) {
        al::BgmLine* bgmLine2 = findPlayingLine();
        if (bgmLine2) bgmLine2->resume(0xA);
    }
    if (mStarLine->mIsJustEnded) {
        al::BgmLine* bgmLine3 = findPlayingLine();
        if (bgmLine3) bgmLine3->resume(0xA);
    }
    if (mMiniGameLine->mIsJustEnded) {
        al::BgmLine* bgmLine4 = findPlayingLine();
        if (bgmLine4) bgmLine4->resume(0xA);
    }
}

// Fades out what plays and starts the other music when that is done.
bool al::BgmLine::startAfterStop(const char* kind, s32 fadeFrames)
{
    bool isActive = mIsActive;
    if (isActive) {
        mNextKind = kind;
        mKind = NULL;
        mStopFrames = fadeFrames;
        al::setNerve((al::LiveActor*)this, &sBgmLineNrvStartAfterStop);
        mPlayer->stop(mStopFrames);
        isActive = true;
    }
    return isActive;
}

void al::BgmLinePlayer::unmuteTrack(s32 trackIndex, s32 fadeFrames)
{
    mTrackCtrl->setTrackMute(trackIndex, false, fadeFrames);
}

void al::BgmLinePlayer::muteTrack(s32 trackIndex, s32 fadeFrames)
{
    mTrackCtrl->setTrackMute(trackIndex, true, fadeFrames);
}

void al::BgmLine::changeTracks(const al::BgmTrackState& state, s32 step)
{
    if (mPlayer->isPlaying()) {
        if (state.mTracks[0] == 1) mPlayer->unmuteTrack(0, step);
        if (state.mTracks[1] == 1) mPlayer->unmuteTrack(1, step);
        if (state.mTracks[2] == 1) mPlayer->unmuteTrack(2, step);
        if (state.mTracks[3] == 1) mPlayer->unmuteTrack(3, step);
        if (state.mTracks[0] == 0) mPlayer->muteTrack(0, step);
        if (state.mTracks[1] == 0) mPlayer->muteTrack(1, step);
        if (state.mTracks[2] == 0) mPlayer->muteTrack(2, step);
        if (state.mTracks[3] == 0) mPlayer->muteTrack(3, step);
    }
}

bool al::BgmLineDirector::startStageLine(const char* kind)
{
    bool isStarted;
    if (mIsKeepHurryUp) {
        mStageLine->setTempoMode(2);
        mMiniGameLine->setTempoMode(2);
        mStarLine->setTempoMode(2);
        mFanfareLine->setTempoMode(2);
    }
    mStageLine->mIsActive = true;
    mMiniGameLine->pause(0);
    mNoteObjLine->pause(0);
    mStageLine->setStartFromFirstBeat(false);
    mFanfareLine->stop(0, false);
    mFanfareLine->mIsActive = false;
    al::BgmLine* stageLine = mStageLine;
    if (!kind) {
        isStarted = stageLine->restart();
    } else {
        isStarted = stageLine->start(kind);
    }
    s32 v19 = isStarted;
    if (mStarLine->mIsActive) mStageLine->pause(0);
    return v19;
}

void al::BgmLine::pause(s32 fadeFrames)
{
    mPauseCtrl->pause(1, fadeFrames);
}

void al::BgmLineDirector::changeVolume(s32 frames, f32 volume)
{
    mStageLine->changeVolume(frames, volume);
    mMiniGameLine->changeVolume(frames, volume);
    mStarLine->changeVolume(frames, volume);
    mFanfareLine->changeVolume(frames, volume);
}

const char* al::StageBgmInfo::findKind(s32 index)
{
    al::BgmKindIndex* bgmKindIndex;
    s32 v;
    s32 kindIndexNum = mKindIndexNum;
    if (kindIndexNum <= 0) {
        v = 0;
    } else {
        v = kindIndexNum & 1;
        s32 i = 0;
        if (v > 0) {
            al::BgmKindIndex* kindIndices = mKindIndices;
            while (kindIndices[i].mIndex != index) {
                i++;
                if (v <= i) goto L14;
            }
            bgmKindIndex = &kindIndices[i];
            return bgmKindIndex->mKind;
        }
    }
L14:;
    if (v < kindIndexNum) {
        al::BgmKindIndex* kindIndices2 = mKindIndices;
        for (;;) {
            if (kindIndices2[v].mIndex == index) {
                bgmKindIndex = &kindIndices2[v];
                return bgmKindIndex->mKind;
            }
            if (kindIndices2[v + 1].mIndex == index) break;
            v += 2;
            if (kindIndexNum <= v) return NULL;
        }
        return kindIndices2[v + 1].mKind;
    }
    return NULL;
}

void al::BgmDirectorNrvPlay::execute(al::NerveKeeper* a1)
{
    al::BgmDirector* host = (al::BgmDirector*)a1->mHost;
    host->mLineDirector->updateLines();
    if (!host->mIsMute) return;
    host->mLineDirector->changeVolume(0, 0.0f);
}
