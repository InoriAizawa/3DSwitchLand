#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class C_003AE5AC;
namespace al { class NerveKeeper; }
namespace al { class SoundResourceLoader; }

// An empty nerve; nothing in the game starts it.
// 0x4 bytes, as far as is known
class C_003AE5AC : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00370694 v00

};

al::SoundResourceLoader* getSoundResourceLoader(); // 001A6EB0
