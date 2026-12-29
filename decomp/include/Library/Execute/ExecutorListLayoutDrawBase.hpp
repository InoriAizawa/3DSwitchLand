#pragma once

#include "Library/Execute/ExecutorListBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorListLayoutDrawBase; }
namespace al { class LayoutActor; }

// 0x14 bytes, as far as is known
class al::ExecutorListLayoutDrawBase : public al::ExecutorListBase
{
public:
    ExecutorListLayoutDrawBase(const char* name) : al::ExecutorListBase(name) {}
    virtual void executeList(); // 003365A8 v08
    virtual bool isActive(); // 00336670 v0C
    virtual void startDraw() = 0; // v10
    void registerActor(al::LayoutActor* actor); // 001E545C

    s32 mMaxLayoutNum; // 8
    s32 mLayoutNum; // C
    al::LayoutActor** mLayouts; // 10
};
