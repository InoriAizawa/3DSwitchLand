#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvTrickHintPanel { class TrickHintPanelNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvTrickHintPanel::TrickHintPanelNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035DD74 v00

};
