#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class TitleSceneStateStreetPassNrvEula;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TitleSceneStateStreetPassNrvEula : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00370CEC v00

};

namespace rp { bool startEulaApplet(bool isHomeButton, bool isSoftwareReset); } // 001CD904
