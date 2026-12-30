#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TreeAPlayerBinderNrvHandStandEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00364B50 v00

};
