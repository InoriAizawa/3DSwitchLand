#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class TitleSceneStateStreetPassNrvEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TitleSceneStateStreetPassNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00370C58 v00

};

namespace rp { void setEulaDisagreed(bool isDisagreed); } // 002125F8
namespace rp { void setStreetPassRestricted(bool isRestricted); } // 00212624
namespace rp { void setStreetPassAllowed(bool isAllowed); } // 0021266C
