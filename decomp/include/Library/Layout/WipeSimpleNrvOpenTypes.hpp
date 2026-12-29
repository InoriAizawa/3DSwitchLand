#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvWipeSimple { class WipeSimpleNrvOpen; } }

// 0x4 bytes, as far as is known
class al::NrvWipeSimple::WipeSimpleNrvOpen : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035A090 v00

};
