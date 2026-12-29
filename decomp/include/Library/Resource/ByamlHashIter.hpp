#pragma once

#include "Types.hpp"

struct S_0033130C_0;
struct S_00331348_0;
namespace al { class ByamlData; }
namespace al { class ByamlHashIter; }
namespace al { class ByamlHashPair; }

// 0x4 bytes, as far as is known
class al::ByamlHashIter
{
public:
    al::ByamlHashPair* findPair(s32 keyIndex); // 00331348
    bool getDataByKey(al::ByamlData* data, s32 key); // 00109C28
    bool getDataByIndex(al::ByamlData* data, s32 index); // 00109CB4
    al::ByamlHashPair* getPairByIndex(s32 index); // 0033130C

    u32* mData; // 0
};

// 0x8 bytes, as far as is known
struct S_0033130C_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
};

// 0x8 bytes, as far as is known
struct S_00331348_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The lower 24 bits of mKeyAndType are the number of the key's name, the upper 8 the type of the value.
// 0x8 bytes, as far as is known
class al::ByamlHashPair
{
public:
    u32 mKeyAndType; // 0
    s32 mValue; // 4
};
