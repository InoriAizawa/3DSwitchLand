#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunBoomerangNrvHold : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00360C00 v00

};
