#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseSelectCourseNrvOpen;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectWorldNrvOpenCourse : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00365A54 v00

};

extern CourseSelectCourseNrvOpen sCourseSelectCourseNrvOpen;
