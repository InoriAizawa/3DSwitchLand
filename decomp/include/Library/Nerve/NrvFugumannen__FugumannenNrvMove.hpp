#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvFugumannen { class FugumannenNrvMove; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvFugumannen::FugumannenNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00351170 v00

};
