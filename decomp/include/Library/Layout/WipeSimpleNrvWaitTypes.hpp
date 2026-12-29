#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvWipeSimple { class WipeSimpleNrvWait; } }

// 0x4 bytes, as far as is known
class al::NrvWipeSimple::WipeSimpleNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035A154 v00

};
