#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvTogezo { class TogezoNrvBlowDown; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvTogezo::TogezoNrvBlowDown : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00349AE8 v00

};
