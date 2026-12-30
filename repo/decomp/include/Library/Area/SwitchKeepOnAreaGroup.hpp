#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001A135C_;
struct S_001A135C_0;
struct S_001A135C_4;
struct S_001A135C_C;
namespace al { class AreaObjGroup; }
namespace al { class IUseStageSwitch; }
namespace al { class SwitchKeepOnAreaGroup; }

// 0xc bytes, as far as is known
struct S_001A135C_
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001A135C_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001A135C_4
{
    al::IUseStageSwitch* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001A135C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
class al::SwitchKeepOnAreaGroup
{
public:
    SwitchKeepOnAreaGroup(al::AreaObjGroup* areaGroup); // 001A135C
    void update(const sead::Vector3f& position); // 0026D3C0

    al::AreaObjGroup* mAreaGroup; // 0
    al::IUseStageSwitch** mOnAreas; // 4
    s32 mMaxOnAreaNum; // 8
    s32 mOnAreaNum; // C
};
