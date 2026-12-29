#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class KeyMoveAndFallPartsNrvWait;
namespace al { class ByamlIter; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KeyMoveAndFallPartsNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036A414 v00
    virtual const char* vf08(); // 0036A404 v08

};

namespace al { bool tryGetArg5(bool* arg, const al::ByamlIter& iter); } // 001BD048
