#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvBreakModel { class BreakModelNrvBreak; } }

// 0x4 bytes, as far as is known
class al::NrvBreakModel::BreakModelNrvBreak : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035A060 v00

};
