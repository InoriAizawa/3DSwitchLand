#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseMiniatureNrvOpen;
class CourseMiniatureNrvOpenBox;
class CourseSelectCourseNrvBoardEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectCourseNrvOpen : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036809C v00

};

extern CourseSelectCourseNrvBoardEnd sCourseSelectCourseNrvBoardEnd;
extern CourseMiniatureNrvOpenBox sCourseMiniatureNrvOpenBox;
extern CourseMiniatureNrvOpen sCourseMiniatureNrvOpen;
