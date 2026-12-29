#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Does nothing, and nothing switches to it.
// 0x4 bytes, as far as is known
class CourseSelectBGNrvEmpty : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0027F504 v00

};
