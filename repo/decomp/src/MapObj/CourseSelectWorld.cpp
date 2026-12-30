#include "MapObj/CourseSelectWorldParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CourseList.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CourseRoadNrvHide.hpp"
#include "Library/Nerve/CourseRoadNrvWait.hpp"
#include "Library/Nerve/CourseSelectWorldNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "MapObj/CourseRoad.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "Save/CourseListStageCourse.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Stage/CourseType.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseRoad::initPlacement(s32 index, bool isOpen, bool isSpecial, f32 interval)
{
    sead::Vector3f trans;
    trans.x = interval * (f32)index;
    trans.y = 0.0f;
    trans.z = 0.0f;
    al::setTrans(this, trans);
    al::setScaleX(this, interval * 0.01f);
    if (!isOpen) {
        al::setNerve(this, &sCourseRoadNrvHide);
    } else {
        al::setNerve(this, &sCourseRoadNrvWait);
    }
    if (!isSpecial) {
        al::startMclAnim(this, "White");
        return;
    }
    al::startMclAnim(this, "Yellow");
}

void CourseSelectWorld::init(const al::ActorInitInfo& info)
{
    al::initExecutorEnemyMovement(this, info);
    al::invalidateClipping(this);
    al::initNerve(this, &sCourseSelectWorldNrvWait, 0);
    makeActorAppeared();
}

CourseSelectWorld::CourseSelectWorld(ProductStageStartParam* startParam, s32 worldIndex, const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo)
    : al::MapObjActor("\203\122\201\133\203\130\221\111\221\360\202\314\202\120\203\217\201\133\203\213\203\150" /* コース選択の１ワールド */)
{
    s32 courseId[2];
    sead::Vector3f backGroundTrans;
    sead::Vector3f courseTrans;
    void* road;
    mStartParam = startParam;
    mWorldIndex = worldIndex;
    mCourseIndex = 0;
    mCourseNum = 0;
    mBackGround = NULL;
    mCourses.mPtrNum = 0;
    mCourses.mPtrNumMax = 0;
    mCourses.ptrs() = NULL;
    mRoads.mPtrNum = 0;
    mRoads.mPtrNumMax = 0;
    mRoads.mPtrs = NULL;
    mCourseNum = mStartParam->getCourseNum(mWorldIndex);
    field<s32>(courseId, 0x0) = mWorldIndex;
    field<s32>(courseId, 0x4) = 0;
    sead::FormatFixedSafeString<32> archiveName;
    if (!((CourseId*)courseId)->isSpecialWorld()) {
        ProductStageStartParam* startParam2 = mStartParam;
        archiveName.format("CourseBackGroundW%d", startParam2->getWorldIndex() + 1);
    } else {
        archiveName.format("CourseBackGroundS%d", ((CourseId*)courseId)->getWorldNumber());
    }
    al::LiveActor* backGroundActor = new al::LiveActor("\203\122\201\133\203\130\224\167\214\151" /* コース背景 */);
    mBackGround = backGroundActor;
    al::initChildActorWithArchiveNameNoPlacementInfo(backGroundActor, info, archiveName, NULL);
    backGroundTrans.x = (f32)(mCourseNum - 1) * 800.0f * 0.5f;
    backGroundTrans.y = 0.0f;
    backGroundTrans.z = 0.0f;
    al::setTrans(mBackGround, backGroundTrans);
    al::LiveActor* backGround = mBackGround;
    backGround->makeActorAppeared();
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mCourses, mCourseNum, NULL, 4);
    s32 courseNum2 = mCourseNum;
    for (s32 i = 0; courseNum2 > i; i++) {
        s32 serialIndex = mStartParam->calcSerialIndex(mWorldIndex, i);
        void* course = NULL;
        if (startParam->getCourseType(serialIndex) != cCourseType_Empty) {
            void* p5 = operator new(32);
            void* newCourse = p5;
            if (newCourse) {
                s32 collectCoinNum_ = mStartParam->getCollectCoinNum(serialIndex);
                const char* p7 = getCourseMiniatureName((s32)mStartParam, serialIndex);
                courseTrans.x = (f32)i * 800.0f;
                courseTrans.y = 0.0f;
                courseTrans.z = 0.0f;
                new (newCourse) CourseSelectCourse(serialIndex, courseTrans, p7, collectCoinNum_, info, layoutInfo);
                p5 = newCourse;
            }
            course = p5;
        }
        mCourses.pushBack((CourseSelectCourse*)course);
        courseNum2 = mCourseNum;
    }
    sead::allocatePtrArrayBuffer(&mRoads, courseNum2 + 1, NULL, 4);
    for (s32 j = 0; mRoads.mPtrNumMax > j; j++) {
        s32 isSpecial = ((CourseId*)courseId)->isSpecialWorld();
        if (j == 0) {
            s32 worldIndex7 = mWorldIndex;
            if (worldIndex7 == 0 || worldIndex7 == 9) goto LBE;
        }
        if (mCourseNum != j || (!isLastWorldSecondHalf(mWorldIndex) && !isLastWorld(mWorldIndex))) {
            s32 roadSerialIndex = mStartParam->calcSerialIndex(mWorldIndex, j);
            road = new CourseRoad();
            al::initCreateActorNoPlacementInfo((al::LiveActor*)road, info);
            ((CourseRoad*)road)->initPlacement(j - 1, isPrevRoadOpen(roadSerialIndex), isSpecial, 800.0f);
            goto LF1;
        }
    LBE:;
        road = NULL;
    LF1:;
        s32 ptrNum2 = mRoads.mPtrNum;
        if (ptrNum2 < mRoads.mPtrNumMax) {
            mRoads.mPtrs[ptrNum2] = road;
            mRoads.mPtrNum++;
        }
    }
}

void al::setScaleX(al::LiveActor* actor, f32 scaleX)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    field<f32>(vcall<s32>(poseKeeper, 0x1C), 0x0) = scaleX;
}

bool isLastWorld(s32 worldIndex)
{
    return worldIndex == 16 ? 1 : 0;
}

bool CourseId::isSpecialWorld()
{
    return rp::getCourseList()->isSpecialWorld(mWorldIndex);
}

bool CourseList::isSpecialWorld(s32 worldIndex)
{
    return mWorldTable->mWorlds[worldIndex]->mIsSpecial;
}

s32 ProductStageStartParam::getCollectCoinNum(s32 serialIndex)
{
    return rp::getCourseList()->getCollectCoinNum(serialIndex);
}

CourseType ProductStageStartParam::getCourseType(s32 serialIndex)
{
    return rp::getCourseList()->getCourseType(serialIndex);
}

void CourseSelectWorldNrvWait::execute(al::NerveKeeper* a1)
{
    CourseSelectWorld* host = (CourseSelectWorld*)a1->mHost;
    for (s32 i = 0; host->mCourses.mPtrNum > i; i++) {
        if ((u32)host->mCourses.mPtrNum > (u32)i) {
            CourseSelectCourse* p = host->mCourses.unsafeAt(i);
            if (p) p->update();
        }
    }
}
