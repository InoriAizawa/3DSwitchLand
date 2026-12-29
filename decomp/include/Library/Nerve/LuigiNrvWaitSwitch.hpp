#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class LuigiNrvHelp;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class LuigiNrvWaitSwitch : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00346874 v00

};

extern LuigiNrvHelp sLuigiNrvHelp;
