#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseSelectCourseNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectCourseNrvBoardEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00368058 v00

};

extern CourseSelectCourseNrvWait sCourseSelectCourseNrvWait;
