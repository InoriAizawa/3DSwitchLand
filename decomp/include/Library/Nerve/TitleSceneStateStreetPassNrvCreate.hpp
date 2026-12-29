#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class TitleSceneStateStreetPassNrvCreate;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TitleSceneStateStreetPassNrvCreate : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00371070 v00

};

namespace al { s32 createStreetPassMessageBox(); } // 001DA5C0
