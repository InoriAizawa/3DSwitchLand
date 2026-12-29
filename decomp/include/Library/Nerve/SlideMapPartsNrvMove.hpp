#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class SoundEmitObjNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SlideMapPartsNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00143CB0 v00
    virtual const char* vf08(); // 0035B884 v08

};

extern SoundEmitObjNrvWait sSoundEmitObjNrvWait;
