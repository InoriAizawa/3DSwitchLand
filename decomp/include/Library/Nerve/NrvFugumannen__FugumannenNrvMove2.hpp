#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvFugumannen { class FugumannenNrvMove2; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvFugumannen::FugumannenNrvMove2 : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003510A8 v00

};
