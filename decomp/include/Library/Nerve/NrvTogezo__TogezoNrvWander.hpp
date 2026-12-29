#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvTogezo { class TogezoNrvWander; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvTogezo::TogezoNrvWander : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00349C20 v00

};
