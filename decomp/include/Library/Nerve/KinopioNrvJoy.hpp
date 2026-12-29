#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KinopioNrvJoy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034B8BC v00

};
