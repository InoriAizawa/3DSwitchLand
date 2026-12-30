#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvGhostPlayer { class GhostPlayerNrvNrv5; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvGhostPlayer::GhostPlayerNrvNrv5 : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0012CA30 v00

};
