#pragma once

#include "Types.hpp"

struct S_00252EBC;
namespace al { class ByamlIter; }

// 0x4 bytes, as far as is known
struct S_00252EBC
{
    s32 unk0; // 0
};

namespace al { bool tryGetShapeModelNo(s32* shapeModelNo, const al::ByamlIter& iter); } // 00252EBC
