#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class ItemStockDirectorNrvIntroduceWait;
class ItemStockDirectorNrvStockEndIntroduce;
class ItemStockDirectorNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ItemStockDirectorNrvStockEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00368E88 v00

};

extern ItemStockDirectorNrvWait sItemStockDirectorNrvWait;
extern ItemStockDirectorNrvStockEndIntroduce sItemStockDirectorNrvStockEndIntroduce;
extern ItemStockDirectorNrvIntroduceWait sItemStockDirectorNrvIntroduceWait;
