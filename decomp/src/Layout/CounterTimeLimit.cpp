#include "Layout/CounterTimeLimit.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCount.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionSetTime.hpp"
#include "System/Application.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 cCounterTimeLimitSignalTimes[3];

CounterTimeLimit::CounterTimeLimit(al::LayoutInitInfo* info)
    : al::LayoutActor("\203\130\203\145\201\133\203\127\203\136\203\103\203\175\201\133" /* ステージタイマー */)
{
    s32 stageTime;
    mTimeUpWaitStep = 0x14;
    mTimeStep = 1;
    mIsStoppedBeforePause = false;
    al::initLayoutActor(this, *info, "CounterTimeLimit", NULL);
    al::createPaneGroup(this, "TimeLimit", 1);
    al::createPaneGroup(this, "Color", 1);
    initNerve(&sCounterTimeLimitNrvCount, 0);
    stageTime = 0x190;
    rp::tryGetStageTimer(&stageTime);
    rp::setStageTimeLeft(stageTime);
    updateTimeText();
    al::startPaneGroupAnim(this, "TimeLimit", "Wait", 0);
    al::startPaneGroupAnim(this, "Color", "ColorWhite", 0);
    if (stageTime <= 0x64) {
        al::startPaneGroupAnim(this, "TimeLimit", "Signal", 0);
        al::startPaneGroupAnim(this, "Color", "ColorRed", 0);
        al::setHurryUpBgmTempo();
    }
    al::LayoutActor::appear();
}

void rp::tryGetStageTimer(s32* time)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
    al::ByamlIter* byamlIter = (al::ByamlIter*)field<s32>(iSceneObj, 0x4);
    if (!byamlIter) return;
    byamlIter->tryGetIntByKey(time, "StageTimer");
}

void al::BgmLineDirector::startHurryUp()
{
    if (mIsKeepHurryUp) return;
    mStageLine->setTempoMode(2);
    mMiniGameLine->setTempoMode(2);
    mStarLine->setTempoMode(2);
    mFanfareLine->setTempoMode(2);
    mStageLine->setStartFromFirstBeat(true);
    al::BgmLine* miniGameLine = mMiniGameLine;
    if (miniGameLine->mIsActive) miniGameLine->setStartFromFirstBeat(true);
    mFanfareLine->mIsActive = true;
    mStageLine->pause(3);
    mMiniGameLine->pause(3);
    mStarLine->pause(3);
    mFanfareLine->stop(0, false);
    mFanfareLine->start("HurryUp");
}

void al::BgmLineDirector::playNoteObjLineNote(s32 noteIndex, f32 tempoRate)
{
    mStageLine->setStartFromFirstBeat(false);
    mFanfareLine->stop(0xA, false);
    mFanfareLine->mIsActive = false;
    mNoteObjLine->playNote(noteIndex, tempoRate);
}

void al::startHurryUpBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->startHurryUp();
}

void al::setHurryUpBgmTempo()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->setTempoMode(2);
}

void al::BgmLineNoteObj::playNote(s32 noteIndex, f32 tempoRate)
{
    mRestNoteNum++;
    mNoteIndex = noteIndex;
    if (readTrackVariable(0, 1) == 0) {
        stop(0, false);
        mRestNoteNum = 0;
        s32 startNote = mNoteIndex - 1;
        startFromTick(startNote * 0x60);
        setTempoRate(tempoRate);
        writeVariable(2, 1);
        writeVariable(0, 0);
    }
    setTempoRate(tempoRate);
}

void al::BgmLineNoteObj::setTempoRate(f32 tempoRate)
{
    mPlayer->setTempoRate(tempoRate);
}

void al::BgmLineNoteObj::startFromTick(s32 tick)
{
    mPlayer->startFromTick(tick);
}

void CounterTimeLimit::updateTimeText()
{
    s32 timeLeft = rp::getStageTimeLeft();
    setTimeText(this, "TxtTime", getTimeLeftToShow());
    for (s32 i = 0; i < 3; i++) {
        s32 signalTime = cCounterTimeLimitSignalTimes[i];
        if (timeLeft == signalTime * 0x16) {
            al::startPaneGroupAnim(this, "TimeLimit", "Signal", 0);
            break;
        }
    }
    if (timeLeft - 0x800 == 0x98) {
        al::startHurryUpBgm();
        al::startPaneGroupAnim(this, "Color", "ColorRed", 0);
    }
    for (s32 j = 1; j <= 0xA; j++) {
        if (timeLeft == j * 0x16) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyTimerCountDown321");
    }
}
