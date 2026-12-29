#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvTrickHintPanel { class TrickHintPanelNrvOff; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvTrickHintPanel::TrickHintPanelNrvOff : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035DE18 v00

};
