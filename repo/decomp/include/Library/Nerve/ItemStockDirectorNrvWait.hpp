#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ItemStockDirectorNrvWait;
struct S_0018AD6C;
struct S_00368E54;
struct S_00368E54_0;
struct S_00368F98;
struct S_00368F98_0;
struct S_00368FB4;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0018AD6C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00368E54
{
    S_00368E54_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00368E54_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00368F98
{
    S_00368F98_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00368F98_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00368FB4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class ItemStockDirectorNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00368E70 v00

};
