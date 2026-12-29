#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D670C_0;
namespace al { class ExecutorListBase; }

// 0x14 bytes, as far as is known
struct S_C_003D670C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// A list of what is updated or drawn together, by the name of its table entry.
// 0x8 bytes, as far as is known
class al::ExecutorListBase
{
public:
    ExecutorListBase(const char* name); // 00243B8C
    virtual ~ExecutorListBase() {} // v00
    virtual void executeList() {} // v08
    virtual bool isActive() { return false; } // v0C

    const char* mName; // 4
};
