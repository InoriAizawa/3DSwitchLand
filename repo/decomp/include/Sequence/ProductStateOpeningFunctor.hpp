#pragma once

#include "Types.hpp"

class ProductStateOpening;
namespace al { class FunctorBase; }

// 0x10 bytes, as far as is known
class ProductStateOpeningFunctor
{
public:
    virtual void call(); // 0039C71C v00
    virtual al::FunctorBase* clone(); // 0039C6DC v04

    ProductStateOpening* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
