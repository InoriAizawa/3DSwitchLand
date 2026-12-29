#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Saves the game after a stage, then goes on to the nerve that was set before.
// 0x4 bytes, as far as is known
class ProductSequenceNrvSave : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00360574 v00

};
