#include "Scene/CourseSelectStateStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectBG.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectMap.hpp"
#include "Layout/CourseSelectWorldButton.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/WindowInterval.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvInterval.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvMessage.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvSave.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvSpecialDokan.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "MapObj/CourseRoad.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Raw.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileWrite.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CourseSelectBG::updateCoursePoints()
{
    s32 checkedCourseId[2];
    s32 courseId[2];
    s32 firstCourseId[2];
    ProductStageStartParam* startParam = mStartParam;
    s32 world = startParam->getWorldIndex();
    s32 courseNum = mStartParam->getCourseNum(world);
    if (courseNum >= 8) courseNum = 8;
    s32 pointNum = courseNum;
    s32 firstSerialIndex = mStartParam->calcSerialIndex(world, 0);
    field<s32>(firstCourseId, 0x0) = world;
    field<s32>(firstCourseId, 0x4) = 0;
    ((CourseId*)firstCourseId)->isSpecialWorld();
    for (s32 i = 0; i < pointNum; i++) {
        new (courseId) CourseId(i + firstSerialIndex);
        new (checkedCourseId) CourseId(i + firstSerialIndex);
        if (isCourseReachable(i + firstSerialIndex) || ((CourseId*)checkedCourseId)->isKoopaCourse() || ((CourseId*)checkedCourseId)->isKinopioHouse()) {
            sead::FormatFixedSafeString<32> paneName("TxtPoint%d", i + 1);
            setPointText(paneName.cstr(), *(CourseId*)courseId);
        }
    }
    if (world >= 8) world--;
    al::startFreezePaneGroupAnim(this, "Map", "WorldColore", 0, (f32)world);
}

// It appears when 30 minutes have gone by since the last time.
bool WindowInterval::tryAppear()
{
    s32 span[2];
    s32 isAppeared;
    sead::calcDateSpanToNow((s64*)span, getGameDataDate());
    s32 v3 = field<s32>(span, 0x0);
    s32 v4 = field<s32>(span, 0x4);
    s32 minutesHigh = (s32)((join(v3, v4) / join(0x3C, 0)) >> 32);
    s32 minutesLow = (s32)(join(v3, v4) / join(0x3C, 0));
    if (-minutesHigh - ((0x1E >= (u32)minutesLow) ^ 1) >= 0) {
        isAppeared = 0;
    } else {
        appear();
        isAppeared = 1;
    }
    return isAppeared;
}

sead::DateTime& getGameDataDate()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    return gameDataHolder->mCommonData->mDate;
}

void CourseSelectStateStartNrvSave::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    s32 serialIndex = host->mStartParam->calcSerialIndex();
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::changeBgmVolume(2, 0x14);
        host->mScene->updateCourseStates();
        rp::setCurrentCourseIndex(serialIndex);
        rp::startSaveDataSaveShowCompleted("SaveData_Save");
    }
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0xA, 0xA, 1);
    if (!rp::updateSaveDataAccess()) return;
    host->mCinemaFrame->tryStartOpen(-1);
    if (host->unk29 != 0) {
        ProductStageStartParam* startParam = host->mStartParam;
        s32 world = startParam->getWorldIndex();
        ProductStageStartParam* startParam2 = host->mStartParam;
        s32 courseIndex = startParam2->getCourseIndex();
        if (world == 2) {
            if (courseIndex != 1) goto L39;
        } else if (world != 4 || courseIndex != 1) {
            goto L39;
        }
        host->mMessageLabel = "WorldButton";
        goto L3E;
    L39:;
        if (rp::isCourseLuigiAppear(serialIndex)) host->mMessageLabel = "AppearLuigi";
    L3E:;
        if (host->mMessageLabel) {
            al::setNerve((al::LiveActor*)host, &sCourseSelectStateStartNrvMessage);
            return;
        }
    }
    al::setNerve((al::LiveActor*)host, &sCourseSelectStateStartNrvInterval);
}

void CourseSelectStateStart::init()
{
    initNerve(&sCourseSelectStateStartNrvSave, 0);
}

void CourseSelectStateStart::appear()
{
    mIsDead = false;
    unk29 = 0;
    if (!al::isNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvSave) && !al::isNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvInterval) && !al::isNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvMessage) && !al::isNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvSpecialDokan)) return;
    rp::changeBgmVolume(2, 0x14);
}

CourseSelectStateStart::CourseSelectStateStart(CourseSelectScene* scene, ProductStageStartParam* startParam, MysteryBoxStreetPass* mysteryBoxStreetPass, const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo)
{
    mScene = scene;
    mStartParam = startParam;
    mCinemaFrame = NULL;
    mWindowInterval = NULL;
    mStartStageMtx = NULL;
    mDokanWorldMapMtx = NULL;
    unk28 = 0;
    unk29 = 0;
    mMessageLabel = NULL;
    mMysteryBoxStreetPass = mysteryBoxStreetPass;
    mCinemaFrame = new al::WipeSimple("\203\126\203\154\203\175\203\164\203\214\201\133\203\200" /* シネマフレーム */, "CinemaFrame", layoutInfo, NULL);
    mWindowInterval = new WindowInterval(layoutInfo);
    ProductStageStartParam* startParam2 = mStartParam;
    s32 world = startParam2->getWorldIndex();
    if (world == 0) mStartStageMtx = &rp::createDemoSceneObjHolder("DemoCourseSelectStartStage", info, -1, scene->mPlayer->mActor, false)->mBaseMtx;
    if (isLastWorldSecondHalf(world)) mKoopaRunawayMtx = &rp::createDemoSceneObjHolder("DemoCourseKoopaRunawayStage", info, -1, scene->mPlayer->mActor, false)->mBaseMtx;
    if (world == 1 || world == 4) mDokanWorldMapMtx = &rp::createDemoSceneObjHolder("DemoDokanWorldMapStage", info, -1, scene->mPlayer->mActor, false)->mBaseMtx;
}

void al::BgmDirector::changeVolume(s32 volumeKind, s32 frames)
{
    bool isMute = mIsMute;
    mVolumeKind = volumeKind;
    if (isMute) {
        mLineDirector->changeVolume(0, 0.0f);
        return;
    }
    f32 bgmVolumeRate2 = getBgmVolumeRate(volumeKind);
    mLineDirector->changeVolume(frames, bgmVolumeRate2);
}

void CourseSelectScene::updateCourseStates()
{
    mLayout->updateCourseStates();
    mWorld->updateRoads();
    mWorld->updateCurrentCourse();
}

void CourseSelectWorld::updateCurrentCourse()
{
    s32 courseIndex = mCourseIndex;
    (mCourses.at(courseIndex))->updatePoint();
}

void CourseSelectWorld::updateRoads()
{
    for (s32 i = 0; mRoads.mPtrNumMax > i; i++) {
        if ((u32)mRoads.mPtrNum > (u32)i && mRoads.mPtrs[i]) {
            s32 serialIndex = mStartParam->calcSerialIndex(mWorldIndex, i);
            void* road = (u32)mRoads.mPtrNum > (u32)i ? mRoads.mPtrs[i] : NULL;
            ((CourseRoad*)road)->setOpen(isPrevRoadOpen(serialIndex));
        }
    }
}

void CourseSelectLayout::updateCourseStates()
{
    mBG->updateCoursePoints();
    mMap->updateCourseIcons();
    mWorldButton->updateWorlds();
}

void CourseSelectStateStart::kill()
{
    mIsDead = true;
    rp::changeBgmVolume(0, 0x14);
}

void rp::changeBgmVolume(s32 volumeKind, s32 frames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->changeVolume(volumeKind, frames);
}

void sead::calcDateSpanToNow(s64* span, const sead::DateTime& date)
{
    s32 buffer[4];
    s32 b50[2];
    nn::fnd::DateTime now;
    s32 month;
    s32 year;
    s32 day;
    s32 hour;
    s32 minute;
    s32 second[2];
    field<s32>(b50, 0x0) = 0;
    field<s32>(b50, 0x4) = 0;
    field<s32>(buffer, 0xC) = (s32)b50;
    nn::fnd::DateTime::getNow((nn::fnd::DateTime*)buffer);
    copy<2>(&now, buffer);
    field<s32>(second, 0x0) = now.getSecond();
    minute = now.getMinute();
    hour = now.getHour();
    day = now.getDay();
    month = now.getMonth();
    year = now.getYear();
    field<s32>(buffer, 0x0) = (s32)&hour;
    field<s32>(buffer, 0x4) = (s32)&minute;
    field<s32>(buffer, 0x8) = (s32)second;
    ((sead::DateTime*)field<s32>(buffer, 0xC))->setUnixTime(year, month, day, *(s32*)field<s32>(buffer, 0x0), *(s32*)field<s32>(buffer, 0x4), *(s32*)field<s32>(buffer, 0x8));
    s32 v3 = field<s32>(b50, 0x0);
    s32 v4 = field<s32>(&date, 0x0);
    s32 v5 = field<s32>(b50, 0x4) - field<s32>(&date, 0x4) - (((u32)v3 >= (u32)v4) ^ 1);
    field<s32>(buffer, 0x0) = v3 - v4;
    field<s32>(buffer, 0x4) = v5;
    copy<2>(span, buffer);
}

void CourseSelectStateStartNrvMessage::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (!al::isLessStep((al::IUseNerve*)host, 0x1E)) {
        if (al::isStep((al::IUseNerve*)host, 0x1E)) rp::startMessageWindow("CourseSelect", host->mMessageLabel, false);
        al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0xA, 0xA, 1);
        if (!rp::isMessageWindowAlive()) al::setNerve((al::LiveActor*)host, &sCourseSelectStateStartNrvInterval);
    }
}

void CourseSelectStateStartNrvInterval::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mWindowInterval->tryAppear();
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0xA, 0xA, 1);
    if (host->mWindowInterval->mIsAlive) return;
    host->kill();
}

void CourseSelectStateStartNrvSpecialDokan::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (!al::isLessStep((al::IUseNerve*)host, 0x1E)) {
        if (al::isStep((al::IUseNerve*)host, 0x1E)) {
            rp::onGameDataFlag("\203\130\203\171\203\126\203\203\203\213\223\171\212\307\217\157\214\273\203\201\203\142\203\132\201\133\203\127" /* スペシャル土管出現メッセージ */);
            rp::startMessageWindow("CourseSelect", "AppearSpecialDokan", false);
        }
        al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0xA, 0xA, 1);
        if (!rp::isMessageWindowAlive()) host->kill();
    }
}
