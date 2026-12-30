#pragma once

#include "Library/Execute/ExecutorListBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ExecutorListLayoutUpdate; }
namespace al { class LayoutActor; }

// 0x14 bytes
class al::ExecutorListLayoutUpdate : public al::ExecutorListBase
{
public:
    ExecutorListLayoutUpdate(const char* name, s32 maxLayoutNum); // 001E3BC0
    virtual void executeList(); // 00336194 v08
    virtual bool isActive(); // 003361F4 v0C
    void registerActor(al::LayoutActor* actor); // 001E3BA8

    s32 mMaxLayoutNum; // 8
    s32 mLayoutNum; // C
    al::LayoutActor** mLayouts; // 10
};
