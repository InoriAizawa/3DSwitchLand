#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class InkOnScreenNrvAppear;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class InkOnScreenNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035AF38 v00
    virtual const char* vf08(); // 0035AF28 v08

};

namespace rp { void startCameraShakeWeak(); } // 001362EC
