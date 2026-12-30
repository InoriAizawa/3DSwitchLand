#pragma once

#include "Types.hpp"

struct S_002715E0_4;
namespace al { class EffectDataTable; }
namespace al { class EffectObjectInfo; }

// 0x4 bytes, as far as is known
struct S_002715E0_4
{
    al::EffectObjectInfo* unk0; // 0
};

// 0x8 bytes, as far as is known
class al::EffectDataTable
{
public:
    EffectDataTable(); // 002715E0

    s32 mObjectNum; // 0
    al::EffectObjectInfo** mObjectInfos; // 4
};
