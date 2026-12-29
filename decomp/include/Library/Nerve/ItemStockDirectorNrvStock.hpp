#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ItemStockDirectorNrvStock : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0018AD6C v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 00368E54 v04

};
