#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CollapseMapPartsNrvFallSign;
class CollapseMapPartsNrvTouch;
class CollapseMapPartsNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CollapseBreakMapPartsNrvBreak : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036C844 v00
    virtual const char* getActionName(); // 0036C834 v08

};

extern CollapseMapPartsNrvWait sCollapseMapPartsNrvWait;
extern CollapseMapPartsNrvTouch sCollapseMapPartsNrvTouch;
extern CollapseMapPartsNrvFallSign sCollapseMapPartsNrvFallSign;
