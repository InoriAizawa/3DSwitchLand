#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ItemStockDirectorNrvStockIntroduce : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00368FB4 v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 00368F98 v04

};
