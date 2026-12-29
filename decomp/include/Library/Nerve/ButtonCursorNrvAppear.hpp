#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class ButtonCursorNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ButtonCursorNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00368D98 v00

};

extern ButtonCursorNrvWait sButtonCursorNrvWait;
