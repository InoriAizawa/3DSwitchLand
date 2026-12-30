#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class CourseSelectSceneNrvOpenCourse;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectSceneNrvOpenCourse : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0017C7F0 v00

};

void openCourse(s32 serialIndex); // 0025BA18
