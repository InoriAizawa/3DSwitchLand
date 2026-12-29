#pragma once

#include "Types.hpp"

class GhostPlayerRecorder;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class GhostPlayerRecorderFunctor
{
public:
    virtual void call(); // 0039C64C v00
    virtual al::FunctorBase* clone(); // 0039C60C v04

    GhostPlayerRecorder* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
