#pragma once

#include "Library/Execute/ExecutorListIUseExecutorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D7760_10;
struct S_C_003D7760_10_0;
namespace al { class ExecutorListIUseExecutorUpdate; }

// 0x8 bytes, as far as is known
struct S_C_003D7760_10
{
    S_C_003D7760_10_0* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003D7760_10_0
{
    s32* unk0; // 0
};

// 0x14 bytes
class al::ExecutorListIUseExecutorUpdate : public al::ExecutorListIUseExecutorBase
{
public:
    ExecutorListIUseExecutorUpdate(const char* name, s32 maxUserNum); // 001E7610
    virtual void executeList(); // 003369E8 v08

};
