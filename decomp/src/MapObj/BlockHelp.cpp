#include "MapObj/BlockHelp.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockHelpNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool rp::isAppearBlockAssist(s32 checkpointIndex)
{
    s32 missNum;
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    s32 courseIndex = playSession->mCourseIndex;
    bool isCleared = getGameDataHolder()->getCurrentFile()->isCourseCleared(courseIndex);
    if (!isCleared) {
        PlaySession* playSession2 = getPlaySession();
        if (playSession2->mCheckpointIndex == checkpointIndex) {
            s32 lastCourseIndex = gameDataFile->getLastCourseIndex();
            if (lastCourseIndex != courseIndex) {
                missNum = gameDataFile->getMissNum(courseIndex);
            } else {
                missNum = gameDataFile->getMissNum(courseIndex, checkpointIndex);
            }
            return missNum >= 5 ? 1 : 0;
        }
    }
    return false;
}

bool rp::isAppearBlockHelp(s32 checkpointIndex)
{
    s32 missNum;
    GameDataFile* gameDataFile = getGameDataHolder()->getCurrentFile();
    PlaySession* playSession = getPlaySession();
    s32 courseIndex = playSession->mCourseIndex;
    bool isCleared = getGameDataHolder()->getCurrentFile()->isCourseCleared(courseIndex);
    if (!isCleared) {
        PlaySession* playSession2 = getPlaySession();
        if (playSession2->mCheckpointIndex == checkpointIndex) {
            s32 lastCourseIndex = gameDataFile->getLastCourseIndex();
            if (lastCourseIndex != courseIndex) {
                missNum = gameDataFile->getMissNum(courseIndex);
            } else {
                missNum = gameDataFile->getMissNum(courseIndex, checkpointIndex);
            }
            return missNum >= 0xA ? 1 : 0;
        }
    }
    return false;
}

// Of the course's start and its checkpoint together.
s32 GameDataFile::getMissNum(s32 serialIndex)
{
    s32 v = 0;
    s32 courseNum = mCourseNum;
    GameDataCourse* courses = mCourses;
    s32 v2 = v;
    do {
        s32 v3 = 0;
        s32 missNums = ((u32)courseNum > (u32)serialIndex ? &courses[serialIndex] : courses)->mMissNums[v2];
        if (missNums >= 0) {
            v3 = 0xFFFF;
            if (missNums <= 0xFFFF) goto L13;
        }
        missNums = v3;
    L13:;
        v2++;
        v += missNums;
    } while (v2 < 2);
    return v;
}

s32 GameDataFile::getMissNum(s32 serialIndex, s32 checkpointIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)serialIndex) courses = &courses[serialIndex];
    s32 missNums = courses->mMissNums[checkpointIndex];
    if (missNums < 0) {
        missNums = 0;
    } else if (0xFFFF < missNums) {
        missNums = 0xFFFF;
    }
    return missNums;
}

s32 rp::getLastCourseIndex()
{
    return getGameDataHolder()->getCurrentFile()->getLastCourseIndex();
}

s32 GameDataFile::getLastCourseIndex()
{
    return mCourseList->calcSerialIndex(8, 7);
}

bool BlockHelp::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return mStateBlockItem->receiveMsg(msg, other, self);
}

void BlockHelp::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    rp::onGameDataFlag("\202\250\217\225\202\257\203\165\203\215\203\142\203\116\217\157\214\273" /* お助けブロック出現 */);
}

void BlockHelp::init(const al::ActorInitInfo& info)
{
    const char* b28;
    s32 b1c;
    const char* p;
    al::tryGetObjectName(&b28, info);
    if (al::isEqualSubString(b28, "BlockHelp")) {
        p = "BlockHelp";
    } else {
        p = "BlockAssist";
    }
    const char* p2 = p;
    al::initActorWithArchiveName(this, info, p, NULL);
    al::initNerve(this, &sBlockHelpNrvWait, 1);
    BlockStateItem* p3 = new BlockStateItem(this, info, p2, true, false);
    mStateBlockItem = p3;
    field<u8>(p3, 0x28) = 1;
    al::initNerveState(this, mStateBlockItem, &sBlockHelpNrvWait, p2);
    b1c = -1;
    al::tryGetArg0(&b1c, info);
    bool v12 = al::isEqualString(p2, "BlockHelp");
    s32 v14 = b1c;
    if (!v12) {
        if (rp::isAppearBlockAssist(v14)) goto L3E;
    } else if (rp::isAppearBlockHelp(v14)) {
        goto L3E;
    }
    makeActorDead();
    return;
L3E:;
    makeActorAppeared();
}

BlockHelp::BlockHelp(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlockItem = NULL;
}

void BlockHelpNrvWait::execute(al::NerveKeeper* a1)
{
    BlockHelp* host = (BlockHelp*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    host->kill();
}
