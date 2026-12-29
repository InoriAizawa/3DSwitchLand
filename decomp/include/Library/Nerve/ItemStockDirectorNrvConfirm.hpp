#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class ItemStockDirectorNrvStartWarp;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ItemStockDirectorNrvConfirm : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00369070 v00

};

extern ItemStockDirectorNrvStartWarp sItemStockDirectorNrvStartWarp;
