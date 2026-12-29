#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CourseSelectStateStartNrvStageClear;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectStateStartNrvStageClear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00372DB8 v00

};

namespace rp { bool isBestTimeUpdated(); } // 0016AF24
namespace rp { void resetBestTimeUpdated(); } // 0016BCC0
