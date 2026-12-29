#pragma once

#include "Types.hpp"

struct S_C_003D75B8_4;
struct S_C_003D75B8_8;
namespace al { class FunctorBase; }
namespace al { class StageSwitchListener; }

// 0x4 bytes, as far as is known
struct S_C_003D75B8_4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D75B8_8
{
    s32* unk0; // 0
};

// 0xc bytes
class al::StageSwitchListener
{
public:
    StageSwitchListener(); // 00242FEC
    virtual void onSwitchOn(); // 001E55E8 v00
    virtual void onSwitchOff(); // 001E5604 v04
    void setOnFunctor(const al::FunctorBase& functor); // 00242FCC
    void setOffFunctor(const al::FunctorBase& functor); // 00242DE8

    al::FunctorBase* mOnFunctor; // 4
    al::FunctorBase* mOffFunctor; // 8
};
