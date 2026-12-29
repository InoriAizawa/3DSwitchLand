#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonGroup;
class ProductStageStartParam;
namespace al { class LayoutInitInfo; }

// The world's map on the bottom screen, with a button for each course.
// 0x68 bytes
class CourseSelectMap : public al::LayoutActor
{
public:
    CourseSelectMap(const al::LayoutInitInfo& info, ProductStageStartParam* startParam); // 0015A364
    virtual void appear(); // 0015A334 v04
    virtual void kill(); // 0015A318 v08
    void updateCourseIcons(); // 00159FE4
    void setActive(bool isActive); // 0015A2B8

    f32 mPointTransX[8]; // 30
    ButtonGroup* mButtonGroup; // 50
    s32 mDecidedIndex; // 54
    ProductStageStartParam* mStartParam; // 58
    bool mIsActive; // 5C
    bool mIsCourseReachable[8]; // 5D
    u8 unk65[0x3];
};
