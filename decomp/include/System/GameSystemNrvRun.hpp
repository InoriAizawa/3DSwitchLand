#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// The game's one state; it runs the sequence.
// 0x4 bytes, as far as is known
class GameSystemNrvRun : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00351208 v00

};
