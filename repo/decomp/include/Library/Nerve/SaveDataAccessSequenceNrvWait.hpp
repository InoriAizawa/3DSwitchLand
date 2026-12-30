#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SaveDataAccessSequenceNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003708C4 v00

};
