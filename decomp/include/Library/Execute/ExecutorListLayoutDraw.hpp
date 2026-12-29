#pragma once

#include "Library/Execute/ExecutorListLayoutDrawBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D766C_10;
struct S_C_003D766C_14;
namespace al { class ExecutorListLayoutDraw; }
namespace al { class LayoutSystem; }
namespace nw { namespace lyt { class Drawer; } }

// 0x8 bytes, as far as is known
struct S_C_003D766C_10
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_C_003D766C_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
    nw::lyt::Drawer* unkC; // C
};

// 0x18 bytes
class al::ExecutorListLayoutDraw : public al::ExecutorListLayoutDrawBase
{
public:
    ExecutorListLayoutDraw(const char* name, s32 maxLayoutNum); // 001E6070
    virtual void startDraw(); // 003367DC v10

    al::LayoutSystem* mLayoutSystem; // 14
};
