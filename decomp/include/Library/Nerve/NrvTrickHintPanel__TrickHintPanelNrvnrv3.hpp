#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvTrickHintPanel { class TrickHintPanelNrvnrv3; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvTrickHintPanel::TrickHintPanelNrvnrv3 : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035DDD8 v00

};
