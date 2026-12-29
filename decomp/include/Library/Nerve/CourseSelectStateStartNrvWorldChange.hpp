#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseSelectPlayerNrvRunFromWorld;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectStateStartNrvWorldChange : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003733AC v00

};

extern CourseSelectPlayerNrvRunFromWorld sCourseSelectPlayerNrvRunFromWorld;
