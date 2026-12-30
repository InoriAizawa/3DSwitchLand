#pragma once

#include "Library/Execute/ExecutorListLayoutDrawBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D7650_10;
struct S_C_003D7650_14;
namespace al { class ExecutorListLayoutDrawBottom; }
namespace al { class LayoutSystem; }
namespace nw { namespace lyt { class Drawer; } }

// 0x8 bytes, as far as is known
struct S_C_003D7650_10
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_C_003D7650_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
    nw::lyt::Drawer* unkC; // C
};

// 0x18 bytes
class al::ExecutorListLayoutDrawBottom : public al::ExecutorListLayoutDrawBase
{
public:
    ExecutorListLayoutDrawBottom(const char* name, s32 maxLayoutNum); // 001E5FC4
    virtual void startDraw(); // 00336798 v10

    al::LayoutSystem* mLayoutSystem; // 14
};
