#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class CourseId;
class ProductStageStartParam;
namespace al { class LayoutInitInfo; }

// The background of the course selection on the bottom screen: the course numbers on the map and the best times.
// 0x4c bytes
class CourseSelectBG : public al::LayoutActor
{
public:
    CourseSelectBG(al::LayoutInitInfo* info, ProductStageStartParam* startParam); // 0014A338
    virtual void appear(); // 00149E98 v04
    virtual void kill(); // 00149E94 v08
    void setPointText(const char* paneName, const CourseId& courseId); // 002CF1C0
    void updateCoursePoints(); // 00149D5C
    void exeWait(); // 0014A034

    s32 mCourseIndex; // 30
    s32 mMiiColor; // 34
    u16 mBestTime; // 38
    u16 mRivalTime; // 3A
    s32 mMiiTexture; // 3C
    s32 mRivalMiiTexture; // 40
    s32 mDefaultMiiTexture; // 44
    ProductStageStartParam* mStartParam; // 48
};
