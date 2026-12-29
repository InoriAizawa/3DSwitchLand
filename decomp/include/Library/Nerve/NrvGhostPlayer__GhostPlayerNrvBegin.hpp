#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvGhostPlayer { class GhostPlayerNrvBegin; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvGhostPlayer::GhostPlayerNrvBegin : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035634C v00

};
