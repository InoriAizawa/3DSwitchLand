#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvTrickHintPanel { class TrickHintPanelNrvOn; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvTrickHintPanel::TrickHintPanelNrvOn : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035DD78 v00

};
