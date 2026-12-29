#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class BlockStateNoteNrvJump;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BlockStateNoteNrvDepress : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00147AF8 v00

};

extern BlockStateNoteNrvJump sBlockStateNoteNrvJump;
