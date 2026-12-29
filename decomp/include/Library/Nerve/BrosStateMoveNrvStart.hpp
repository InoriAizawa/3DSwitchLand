#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BrosStateMoveNrvStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035A5D8 v00

};
