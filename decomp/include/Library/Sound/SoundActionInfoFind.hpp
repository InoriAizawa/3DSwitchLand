#pragma once

#include "Library/Sound/SePositionReset.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00334348_;
struct S_00334348_14;
struct S_003343AC_0;
struct S_003343AC_0_24;
namespace al { class SoundDataBase; }
namespace al { class SoundDataBaseHolder; }
namespace al { class SoundUserInfo; }

// 0x4 bytes, as far as is known
struct S_003343AC_0_24
{
    al::SoundUserInfo* unk0; // 0
};

// 0x4 bytes, as far as is known
class al::SoundDataBaseHolder
{
public:
    SoundDataBaseHolder(); // 00260418
    al::SoundUserInfo* findUserInfo(const sead::SafeString& name); // 003343AC

    al::SoundDataBase* mDataBase; // 0
};

// 0x4 bytes, as far as is known
struct S_00334348_14
{
    S_00334348_* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00334348_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_003343AC_0
{
    u8 unk0[0x1c];
    al::SeEmitterHolder unk1C; // 1C
};
