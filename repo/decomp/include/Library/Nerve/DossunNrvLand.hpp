#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class DossunNrvLand : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003476B8 v00

};
