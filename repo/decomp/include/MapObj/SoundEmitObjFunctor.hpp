#pragma once

#include "Types.hpp"

class SoundEmitObj;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class SoundEmitObjFunctor
{
public:
    virtual void call(); // 0039BA84 v00
    virtual al::FunctorBase* clone(); // 0039BA44 v04

    SoundEmitObj* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

extern u8 data_003D5B5C[];
