#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseRoadNrvOpen;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectWorldNrvOpenRoad : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003659B0 v00

};

extern CourseRoadNrvOpen sCourseRoadNrvOpen;
