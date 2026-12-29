#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class WipeCurtainNrvResultWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class WipeCurtainNrvCloseResult : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00367BD4 v00

};

extern WipeCurtainNrvResultWait sWipeCurtainNrvResultWait;
