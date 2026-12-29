#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class CourseSelectCourse;
class CourseSelectPlayer;
class ProductStageStartParam;
namespace al { class ActorInitInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

// The miniatures of the courses of one world on the course select.
// 0x8c bytes
class CourseSelectWorld : public al::MapObjActor
{
public:
    CourseSelectWorld(ProductStageStartParam* startParam, s32 worldIndex, const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo); // 0017DA6C
    virtual void init(const al::ActorInitInfo& info); // 0017DA30 v04
    void updateIcons(CourseSelectPlayer* player); // 0017D998
    void updateCurrentCourse(); // 00258040
    void updateRoads(); // 0025805C
    void startStretchPath(); // 0017D958
    void startOpenCourse(); // 0017D98C
    void reactClosed(); // 00187ED4
    void reactMiniature(); // 00188574
    void startMysteryBoxIn(); // 00187FF8
    void startMysteryBoxOut(); // 00188028
    void endMysteryBox(); // 00212200
    bool isWait(); // 0032B348

    ProductStageStartParam* mStartParam; // 60
    s32 mWorldIndex; // 64
    s32 mCourseIndex; // 68
    s32 mCourseNum; // 6C
    al::LiveActor* mBackGround; // 70
    sead::PtrArray<CourseSelectCourse> mCourses; // 74
    sead::PtrArrayImpl mRoads; // 80
};
