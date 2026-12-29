#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunBoomerangNrvCatch : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00360C14 v00

};
