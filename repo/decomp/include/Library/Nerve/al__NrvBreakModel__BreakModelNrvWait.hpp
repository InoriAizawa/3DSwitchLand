#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvBreakModel { class BreakModelNrvWait; } }

// 0x4 bytes, as far as is known
class al::NrvBreakModel::BreakModelNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035A05C v00

};
