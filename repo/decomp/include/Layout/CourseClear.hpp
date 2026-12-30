#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class CourseId;
namespace al { class LayoutInitInfo; }

// The headline of a cleared course; the last digit of the time left picks its fireworks.
// 0x38 bytes
class CourseClear : public al::LayoutActor
{
public:
    CourseClear(const al::LayoutInitInfo& info, const CourseId& courseId); // 0012BB34
    virtual void appear(); // 0012B9DC v04
    void exeAppear(); // 0012BA04

    const char* mAppearEffectName; // 30
    bool mIsLastCourse; // 34
    u8 unk35[0x3];
};
