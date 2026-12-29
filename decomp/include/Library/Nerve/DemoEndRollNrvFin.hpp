#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class DemoEndRollNrvFadeOut;
class StaffRollLayoutHolderNrvFin;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class DemoEndRollNrvFin : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00361974 v00

};

extern DemoEndRollNrvFadeOut sDemoEndRollNrvFadeOut;
extern StaffRollLayoutHolderNrvFin sStaffRollLayoutHolderNrvFin;
