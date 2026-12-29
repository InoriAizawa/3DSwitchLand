#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class KeyMoveAndFallPartsNrvFall;
namespace al { class ByamlIter; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KeyMoveAndFallPartsNrvFall : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0018DAE8 v00
    virtual const char* getActionName(); // 0036A3A4 v08

};

namespace al { bool tryGetArg6(f32* arg, const al::ByamlIter& iter); } // 001BD058
