#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class WipeCurtainNrvCloseWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class WipeCurtainNrvClose : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00367DE8 v00

};

extern WipeCurtainNrvCloseWait sWipeCurtainNrvCloseWait;
