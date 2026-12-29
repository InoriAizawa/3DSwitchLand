#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class RollingShakeMapPartsNrvShake : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00199504 v00

};
