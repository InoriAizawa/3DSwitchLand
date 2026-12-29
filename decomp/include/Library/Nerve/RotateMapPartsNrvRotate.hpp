#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class RotateMapPartsNrvRotate;
namespace al { class LiveActor; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class RotateMapPartsNrvRotate : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035D960 v00
    virtual const char* getActionName(); // 0035D950 v08

};

namespace al { void rotateQuatLocalAxisDegree(al::LiveActor* actor, s32 axis, f32 degree); } // 002416DC
