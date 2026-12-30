#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseSelectStateExitNrvRunToNextWorld;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectSceneNrvStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00365614 v00

};

extern CourseSelectStateExitNrvRunToNextWorld sCourseSelectStateExitNrvRunToNextWorld;
