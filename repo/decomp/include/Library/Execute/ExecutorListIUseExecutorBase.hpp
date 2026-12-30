#pragma once

#include "Library/Execute/ExecutorListBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorListIUseExecutorBase; }

// A list of objects that are neither actors nor layouts, only something to update or draw.
// 0x14 bytes, as far as is known
class al::ExecutorListIUseExecutorBase : public al::ExecutorListBase
{
public:
    ExecutorListIUseExecutorBase(const char* name) : al::ExecutorListBase(name) {}
    virtual bool isActive(); // 00336744 v0C
    void registerUser(void* user); // 001E5F04

    s32 mMaxUserNum; // 8
    s32 mUserNum; // C
    void** mUsers; // 10
};
