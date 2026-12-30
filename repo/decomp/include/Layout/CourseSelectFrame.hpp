#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class CourseId;
namespace al { class ActorInitInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

// The upper frame of the course select: name of the course, star coins, best time and the item in stock.
// 0x3c bytes
class CourseSelectFrame : public al::LayoutActor
{
public:
    CourseSelectFrame(const char* name); // 0017BA64
    virtual void kill(); // 0017BA28 v08
    virtual void init(const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo); // 0017B870 v28
    void setStageCourse(const CourseId& courseId, s32 serialIndex); // 0017B378
    void setOtherCourse(const CourseId& courseId); // 0017B758
    void skipAnim(); // 0017B568
    void startCollectCoinScale(bool isCourseClosed); // 0017B5DC
    void setCollectCoinScale(bool isCourseClosed); // 0017B6F4
    void hide(bool isKeepCollectCoin); // 00256820

    al::LiveActor* mStockItem; // 30
    bool mIsCourseClosed; // 34
    u8 unk35[0x3];
    s32 mStarNum; // 38
};
