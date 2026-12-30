#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// The game never uses these two nerves: a button that sounds as soon as it is pushed and then waits again.
// 0x4 bytes, as far as is known
class ButtonPushNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00371438 v00

};
