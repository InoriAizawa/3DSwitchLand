#pragma once

#include "Library/Execute/ExecutorListIUseExecutorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D7638_10;
struct S_C_003D7638_10_0;
struct S_C_003D7638_10_0_0;
namespace al { class ExecutorListIUseExecutorDraw; }

// 0x8 bytes, as far as is known
struct S_C_003D7638_10
{
    S_C_003D7638_10_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_003D7638_10_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003D7638_10_0
{
    S_C_003D7638_10_0_0* unk0; // 0
};

// 0x14 bytes
class al::ExecutorListIUseExecutorDraw : public al::ExecutorListIUseExecutorBase
{
public:
    ExecutorListIUseExecutorDraw(const char* name, s32 maxUserNum); // 001E5F1C
    virtual void executeList(); // 00336758 v08

};
