#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ProductStateTitleNrvDestroy;
namespace al { class NerveKeeper; }

// Frees the title's scene, and goes on to load the second set of resident resources if they are not there yet.
// 0x4 bytes, as far as is known
class ProductStateTitleNrvDestroy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00367004 v00

};

void initGameDataDate(); // 0014C0AC
namespace rp { bool isNeedLoadSecondResident(); } // 00329058

extern s32 data_003EF534;
