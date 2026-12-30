#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseSelectStateExitNrvChangePlayer;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectSceneNrvChangePlayer : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00365898 v00

};

extern CourseSelectStateExitNrvChangePlayer sCourseSelectStateExitNrvChangePlayer;
