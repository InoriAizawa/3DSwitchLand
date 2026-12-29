#pragma once

#include "Types.hpp"

namespace al { class FunctorBase; }
namespace al { class SaveDataDirector; }
namespace al { class SaveDataDirectorFunctor; }

// 0x10 bytes, as far as is known
class al::SaveDataDirectorFunctor
{
public:
    virtual void call(); // 0039CF3C v00
    virtual al::FunctorBase* clone(); // 0039CEFC v04

    al::SaveDataDirector* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
