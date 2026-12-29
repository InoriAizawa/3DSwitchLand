#pragma once


namespace al { class IUseNerve; }
namespace al { class Nerve; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::IUseNerve
{
public:
    virtual al::NerveKeeper* getNerveKeeper() = 0; // v00

};

namespace rp { void setPatapataWingWarpBgm(const char* bgmName); } // 0025895C
namespace al { bool updateNerveStateAndNextNerve(al::IUseNerve* user, al::Nerve* nextNerve); } // 002589A8
